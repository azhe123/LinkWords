#include "GraphNode.h"
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsScene>
#include <QCursor>

GraphNode::GraphNode(const QString& word, NodeType type, double relevance, QGraphicsItem* parent)
    : QGraphicsItem(parent), m_word(word), m_type(type), m_relevance(relevance)
{
    setAcceptHoverEvents(true);
    setCursor(QCursor(Qt::PointingHandCursor));

    switch(type) {
        case Center:
            m_color = QColor("#f87171");
            m_radius = 50;
            break;
        case Synonym:
            m_color = QColor("#38bdf8");
            m_radius = 30 + relevance * 15;
            break;
        case Antonym:
            m_color = QColor("#fbbf24");
            m_radius = 30 + relevance * 15;
            break;
        case FormSimilar:
            m_color = QColor("#34d399");
            m_radius = 30 + relevance * 15;
            break;
    }
}

QRectF GraphNode::boundingRect() const
{
    return QRectF(-m_radius - 10, -m_radius - 10, 
                  m_radius * 2 + 20, m_radius * 2 + 20);
}

void GraphNode::paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*)
{
    painter->setRenderHint(QPainter::Antialiasing);

    // 发光效果（多层）
    if (m_hovered || m_type == Center) {
        for (int i = 3; i >= 1; --i) {
            painter->setPen(Qt::NoPen);
            painter->setBrush(QColor(m_color.red(), m_color.green(), m_color.blue(), 25 * i));
            painter->drawEllipse(QPointF(0, 0), m_radius + i * 6, m_radius + i * 6);
        }
    }

    // 主圆形
    QRadialGradient gradient(0, 0, m_radius);
    gradient.setColorAt(0, m_color.lighter(140));
    gradient.setColorAt(1, m_color);

    painter->setBrush(gradient);
    painter->setPen(QPen(Qt::white, 2));
    painter->drawEllipse(QPointF(0, 0), m_radius, m_radius);

    // 边框高亮
    if (m_hovered) {
        painter->setPen(QPen(m_color.lighter(180), 3));
        painter->drawEllipse(QPointF(0, 0), m_radius + 3, m_radius + 3);
    }

    // 文字
    painter->setPen(m_type == Center ? Qt::white : QColor("#0f172a"));
    QFont font = painter->font();
    font.setBold(true);
    font.setPointSize(m_type == Center ? 13 : 10);
    painter->setFont(font);

    QRectF textRect(-m_radius, -12, m_radius * 2, 24);
    painter->drawText(textRect, Qt::AlignCenter, m_word);

    if (m_type == Center) {
        font.setPointSize(9);
        font.setBold(false);
        painter->setFont(font);
        painter->setPen(QColor("#fecaca"));
        QRectF hintRect(-m_radius, 8, m_radius * 2, 20);
        painter->drawText(hintRect, Qt::AlignCenter, "点击查询");
    }
}

void GraphNode::setPosition(const QPointF& pos)
{
    setPos(pos);
}

QPointF GraphNode::getCenterPos() const
{
    return pos();
}

void GraphNode::mousePressEvent(QGraphicsSceneMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        if (scene()) {
            scene()->clearSelection();
            setSelected(true);
        }
    }
    QGraphicsItem::mousePressEvent(event);
}

void GraphNode::hoverEnterEvent(QGraphicsSceneHoverEvent*)
{
    m_hovered = true;
    update();
    setZValue(10);
}

void GraphNode::hoverLeaveEvent(QGraphicsSceneHoverEvent*)
{
    m_hovered = false;
    update();
    setZValue(0);
}
