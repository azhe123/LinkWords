#include "WordGraphView.h"
#include "GraphNode.h"
#include "GraphEdge.h"
#include "Theme.h"
#include <QWheelEvent>
#include <QTimer>
#include <QVariantAnimation>
#include <QtMath>
#include <cmath>

WordGraphView::WordGraphView(QWidget* parent)
    : QGraphicsView(parent)
{
    m_scene = new QGraphicsScene(this);
    setScene(m_scene);

    setRenderHint(QPainter::Antialiasing);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorViewCenter);
    setMinimumSize(500, 400);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    setBackgroundBrush(QBrush(QColor(Theme::colors().graphBg)));
    m_scene->setSceneRect(-400, -300, 800, 600);
}

void WordGraphView::displayWord(const WordEntry& entry)
{
    clearGraph();

    // 中心节点
    m_centerNode = new GraphNode(entry.word, GraphNode::Center, 1.0);
    m_centerNode->setPosition(QPointF(0, 0));
    m_scene->addItem(m_centerNode);
    m_nodes.append(m_centerNode);

    // 近义词（左侧区域）
    for (int i = 0; i < entry.synonyms.size() && i < 4; ++i) {
        double rel = 0.95 - i * 0.05;
        double angle = 210 + i * 20;
        double rad = angle * M_PI / 180.0;
        double dist = 160 + (1.0 - rel) * 120;
        double x = dist * cos(rad);
        double y = dist * sin(rad);

        GraphNode* node = new GraphNode(entry.synonyms[i], GraphNode::Synonym, rel);
        node->setPosition(QPointF(x, y));
        node->setOpacity(0.0);
        m_scene->addItem(node);
        m_nodes.append(node);
        GraphEdge* edge = new GraphEdge(m_centerNode, node, rel);
        edge->setAnimationProgress(0.0);
        m_edges.append(edge);
        m_scene->addItem(edge);
    }

    // 反义词（右侧区域）
    for (int i = 0; i < entry.antonyms.size() && i < 3; ++i) {
        double rel = 0.92 - i * 0.04;
        double angle = 330 + i * 20;
        double rad = angle * M_PI / 180.0;
        double dist = 160 + (1.0 - rel) * 120;
        double x = dist * cos(rad);
        double y = dist * sin(rad);

        GraphNode* node = new GraphNode(entry.antonyms[i], GraphNode::Antonym, rel);
        node->setPosition(QPointF(x, y));
        node->setOpacity(0.0);
        m_scene->addItem(node);
        m_nodes.append(node);
        GraphEdge* edge = new GraphEdge(m_centerNode, node, rel);
        edge->setAnimationProgress(0.0);
        m_edges.append(edge);
        m_scene->addItem(edge);
    }

    // 形近词（下方区域）
    for (int i = 0; i < entry.confusables.size() && i < 4; ++i) {
        double rel = 0.88 - i * 0.03;
        double angle = 90 + i * 15 - 22;
        double rad = angle * M_PI / 180.0;
        double dist = 160 + (1.0 - rel) * 120;
        double x = dist * cos(rad);
        double y = dist * sin(rad);

        GraphNode* node = new GraphNode(entry.confusables[i], GraphNode::FormSimilar, rel);
        node->setPosition(QPointF(x, y));
        node->setOpacity(0.0);
        m_scene->addItem(node);
        m_nodes.append(node);
        GraphEdge* edge = new GraphEdge(m_centerNode, node, rel);
        edge->setAnimationProgress(0.0);
        m_edges.append(edge);
        m_scene->addItem(edge);
    }

    startEdgeFirstAnimation();
}

void WordGraphView::displayRelatedWords(const QString& centerWord,
                                         const QList<GraphRelation>& related)
{
    clearGraph();

    m_centerNode = new GraphNode(centerWord, GraphNode::Center, 1.0);
    m_centerNode->setPosition(QPointF(0, 0));
    m_scene->addItem(m_centerNode);
    m_nodes.append(m_centerNode);

    int count = qMin(related.size(), 12);
    for (int i = 0; i < count; ++i) {
        const auto& rel = related[i];
        double relevance = qMax(0.3, 1.0 - rel.distance * 0.3);
        double angle = 360.0 * i / count;
        double rad = angle * M_PI / 180.0;
        double distance = 170 + (1.0 - relevance) * 130;

        double x = distance * cos(rad);
        double y = distance * sin(rad);

        GraphNode::NodeType type;
        if (rel.type == 0)
            type = GraphNode::Synonym;
        else if (rel.type == 1)
            type = GraphNode::Antonym;
        else if (rel.type == 2)
            type = GraphNode::FormSimilar;
        else
            type = GraphNode::Semantic;

        GraphNode* node = new GraphNode(rel.word, type, relevance);
        node->setPosition(QPointF(x, y));
        node->setOpacity(0.0);
        m_scene->addItem(node);
        m_nodes.append(node);
        GraphEdge* edge = new GraphEdge(m_centerNode, node, relevance);
        edge->setAnimationProgress(0.0);
        m_edges.append(edge);
        m_scene->addItem(edge);
    }

    startEdgeFirstAnimation();
}

void WordGraphView::clearGraph()
{
    // 终止正在进行的动画
    if (m_transitionAnim) {
        m_transitionAnim->stop();
        m_transitionAnim->deleteLater();
        m_transitionAnim = nullptr;
    }

    m_animGeneration++;

    for (auto* edge : m_edges) {
        m_scene->removeItem(edge);
        delete edge;
    }
    m_edges.clear();

    for (auto* node : m_nodes) {
        m_scene->removeItem(node);
        delete node;
    }
    m_nodes.clear();
    m_centerNode = nullptr;
}

void WordGraphView::startEdgeFirstAnimation()
{
    int gen = ++m_animGeneration;
    if (m_edges.isEmpty()) return;

    // 按目标节点角度排序边（顺时针：-180° ~ 180° → 0° ~ 360°）
    struct EdgeInfo { qreal angle; GraphEdge* edge; GraphNode* node; };
    QVector<EdgeInfo> infos;
    for (auto* edge : m_edges) {
        GraphNode* dest = edge->dest();
        QPointF pos = dest->pos();
        qreal angle = qAtan2(pos.y(), pos.x()) * 180.0 / M_PI;
        if (angle < 0) angle += 360;
        infos.append({angle, edge, dest});
    }
    std::sort(infos.begin(), infos.end(),
              [](const EdgeInfo& a, const EdgeInfo& b) { return a.angle < b.angle; });

    const int EDGE_DURATION = 200;
    const int STAGGER = 60;
    const int NODE_FADE = 80;

    for (int k = 0; k < infos.size(); ++k) {
        auto startEdge = [this, gen, edge = infos[k].edge, node = infos[k].node](int delay) {
            auto fire = [this, gen, edge, node]() {
                if (gen != m_animGeneration) return;
                // 边延伸动画
                auto* anim = new QVariantAnimation(this);
                anim->setDuration(EDGE_DURATION);
                anim->setStartValue(0.0);
                anim->setEndValue(1.0);
                anim->setEasingCurve(QEasingCurve::OutCubic);
                connect(anim, &QVariantAnimation::valueChanged, this, [edge](const QVariant& val) {
                    edge->setAnimationProgress(val.toReal());
                });
                // 边延伸完毕后节点淡入
                connect(anim, &QVariantAnimation::finished, this, [this, gen, node]() {
                    if (gen != m_animGeneration) return;
                    auto* fade = new QVariantAnimation(this);
                    fade->setDuration(NODE_FADE);
                    fade->setStartValue(0.0);
                    fade->setEndValue(1.0);
                    connect(fade, &QVariantAnimation::valueChanged, this, [node](const QVariant& val) {
                        node->setOpacity(val.toReal());
                    });
                    fade->start(QAbstractAnimation::DeleteWhenStopped);
                });
                anim->start(QAbstractAnimation::DeleteWhenStopped);
            };
            if (delay > 0)
                QTimer::singleShot(delay, this, fire);
            else
                fire(); // 第一条边立即开始，无延迟
        };
        startEdge(k * STAGGER);
    }

    viewport()->update();
}

void WordGraphView::animateNodeToCenter(GraphNode* node)
{
    if (m_transitionAnim || !node) return;

    QString word = node->getWord();
    QPointF startPos = node->pos();

    m_transitionAnim = new QVariantAnimation(this);
    m_transitionAnim->setDuration(200);
    m_transitionAnim->setStartValue(0.0);
    m_transitionAnim->setEndValue(1.0);
    m_transitionAnim->setEasingCurve(QEasingCurve::OutCubic);

    connect(m_transitionAnim, &QVariantAnimation::valueChanged, this, [this, node, startPos](const QVariant& val) {
        if (!m_nodes.contains(node)) return;
        qreal t = val.toReal();
        node->setPos(startPos * (1.0 - t));
        node->setScale(1.0 + t * 0.3);
    });

    connect(m_transitionAnim, &QVariantAnimation::finished, this, [this, word]() {
        m_transitionAnim->deleteLater();
        m_transitionAnim = nullptr;
        emit wordClicked(word, QPointF(0, 0));
    });

    m_transitionAnim->start();
}

void WordGraphView::resizeEvent(QResizeEvent* event)
{
    QGraphicsView::resizeEvent(event);
}

void WordGraphView::wheelEvent(QWheelEvent* event)
{
    qreal scaleFactor = pow(2.0, event->angleDelta().y() / 480.0);
    scale(scaleFactor, scaleFactor);
}

void WordGraphView::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton && !m_transitionAnim) {
        QPointF scenePos = mapToScene(event->pos());
        QGraphicsItem* item = m_scene->itemAt(scenePos, transform());
        if (item) {
            GraphNode* node = dynamic_cast<GraphNode*>(item);
            if (node && node != m_centerNode) {
                animateNodeToCenter(node);
                return;
            }
        }
    }
    QGraphicsView::mousePressEvent(event);
}
