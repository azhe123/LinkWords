#include "GraphEdge.h"
#include "GraphNode.h"
#include <QPainter>
#include <QtMath>

GraphEdge::GraphEdge(GraphNode* source, GraphNode* dest, double relevance, QGraphicsItem* parent)
    : QGraphicsItem(parent), m_source(source), m_dest(dest), m_relevance(relevance)
{
    setZValue(-1);
    updatePosition();
}

QRectF GraphEdge::boundingRect() const
{
    qreal extra = 20;
    return QRectF(m_sourcePoint, m_destPoint).normalized().adjusted(-extra, -extra, extra, extra);
}

void GraphEdge::paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*)
{
    // 计算控制点，让连线微微弯曲
    QPointF mid = (m_sourcePoint + m_destPoint) / 2;
    QPointF ctrl = mid;

    // 根据节点位置计算垂直偏移，产生自然弯曲
    qreal dx = m_destPoint.x() - m_sourcePoint.x();
    qreal dy = m_destPoint.y() - m_sourcePoint.y();
    qreal len = sqrt(dx*dx + dy*dy);
    if (len > 0) {
        // 垂直偏移量，距离越远弯曲越小
        qreal offset = 15 * (1.0 - qMin(len / 300.0, 1.0));
        ctrl.setX(mid.x() - dy / len * offset);
        ctrl.setY(mid.y() + dx / len * offset);
    }

    QPainterPath path;
    path.moveTo(m_sourcePoint);
    path.quadTo(ctrl, m_destPoint);

    QColor lineColor;
    if (m_relevance > 0.9) lineColor = QColor("#38bdf8");
    else if (m_relevance > 0.8) lineColor = QColor("#34d399");
    else lineColor = QColor("#64748b");

    // 发光层
    painter->setPen(QPen(lineColor, 5, Qt::SolidLine, Qt::RoundCap));
    painter->setOpacity(0.15);
    painter->drawPath(path);

    // 主线条
    painter->setPen(QPen(lineColor, 1.5 + m_relevance * 2, Qt::SolidLine, Qt::RoundCap));
    painter->setOpacity(0.7);
    painter->drawPath(path);

    // 关联度标签（放在曲线中点）
    QPointF textPos = path.pointAtPercent(0.5);
    QString relText = QString::number(static_cast<int>(m_relevance * 100)) + "%";

    painter->setOpacity(0.5);
    painter->setPen(lineColor);
    QFont font = painter->font();
    font.setPointSize(8);
    painter->setFont(font);
    painter->drawText(textPos.x() - 15, textPos.y() - 8, 30, 16, Qt::AlignCenter, relText);

    painter->setOpacity(1.0);
}

void GraphEdge::updatePosition()
{
    m_sourcePoint = m_source->getCenterPos();
    m_destPoint = m_dest->getCenterPos();
    prepareGeometryChange();
}
