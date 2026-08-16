#include "WordGraphView.h"
#include "GraphNode.h"
#include "GraphEdge.h"
#include <QWheelEvent>
#include <QTimer>
#include <QtMath>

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

    setBackgroundBrush(QBrush(QColor("#1e293b")));
    m_scene->setSceneRect(-400, -300, 800, 600);
}

void WordGraphView::displayWord(const WordEntry& entry)
{
    clearGraph();

    m_centerNode = new GraphNode(entry.word, GraphNode::Center, 1.0);
    m_centerNode->setPosition(QPointF(0, 0));
    m_scene->addItem(m_centerNode);
    m_nodes.append(m_centerNode);

    QVector<QPair<QString, double>> synonyms, antonyms, formSimilars;

    for (int i = 0; i < entry.synonyms.size() && i < 3; ++i) {
        double rel = 0.95 - i * 0.05;
        synonyms.append({entry.synonyms[i], rel});
    }
    for (int i = 0; i < entry.antonyms.size() && i < 3; ++i) {
        double rel = 0.92 - i * 0.04;
        antonyms.append({entry.antonyms[i], rel});
    }
    for (int i = 0; i < entry.related.size() && i < 2; ++i) {
        double rel = 0.88 - i * 0.03;
        formSimilars.append({entry.related[i], rel});
    }

    auto createNodes = [&](const QVector<QPair<QString, double>>& words, GraphNode::NodeType type, double baseAngle) {
        int count = words.size();
        if (count == 0) return;

        double angleStep = 120.0 / (count + 1);
        double startAngle = baseAngle - 60;

        for (int i = 0; i < count; ++i) {
            const auto& [word, rel] = words[i];
            double angle = (startAngle + angleStep * (i + 1)) * M_PI / 180.0;
            // 增大基础距离，让节点更分散
            double distance = 180 + (1.0 - rel) * 150;

            double x = distance * cos(angle);
            double y = distance * sin(angle);

            GraphNode* node = new GraphNode(word, type, rel);
            node->setPosition(QPointF(x, y));
            m_scene->addItem(node);
            m_nodes.append(node);

            GraphEdge* edge = new GraphEdge(m_centerNode, node, rel);
            m_scene->addItem(edge);
            m_edges.append(edge);
        }
    };

    createNodes(synonyms, GraphNode::Synonym, 270);
    createNodes(antonyms, GraphNode::Antonym, 30);
    createNodes(formSimilars, GraphNode::FormSimilar, 150);

    animateLayout();
    viewport()->update();
}

void WordGraphView::clearGraph()
{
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

void WordGraphView::animateLayout()
{
    for (int i = 0; i < m_nodes.size(); ++i) {
        auto* node = m_nodes[i];
        QPointF finalPos = node->pos();
        node->setPos(finalPos * 0.1);

        QTimer::singleShot(50 + i * 80, [node, finalPos]() {
            node->setPos(finalPos);
        });
    }
}

void WordGraphView::resizeEvent(QResizeEvent* event)
{
    QGraphicsView::resizeEvent(event);
    fitInView(m_scene->sceneRect(), Qt::KeepAspectRatio);
}

void WordGraphView::wheelEvent(QWheelEvent* event)
{
    qreal scaleFactor = pow(2.0, event->angleDelta().y() / 480.0);
    scale(scaleFactor, scaleFactor);
}

void WordGraphView::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        QPointF scenePos = mapToScene(event->pos());
        QGraphicsItem* item = m_scene->itemAt(scenePos, transform());
        if (item) {
            GraphNode* node = dynamic_cast<GraphNode*>(item);
            if (node && node != m_centerNode) {
                emit wordClicked(node->getWord());
            }
        }
    }
    QGraphicsView::mousePressEvent(event);
}

void WordGraphView::onNodeClicked()
{
}
