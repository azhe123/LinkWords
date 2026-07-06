#include "GraphEdge.h"
#include "GraphNode.h"
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

GraphEdge::GraphEdge(GraphNode* source, GraphNode* dest, double relevance, QGraphicsItem* parent)
    : QGraphicsItem(parent), m_source(source), m_dest(dest), m_relevance(relevance)
{
    setZValue(-1);
}

QRectF GraphEdge::boundingRect() const
{
    QPointF sp = m_source->getCenterPos();
    QPointF dp = m_dest->getCenterPos();
    qreal extra = 20;
    return QRectF(sp, dp).normalized().adjusted(-extra, -extra, extra, extra);
}

void GraphEdge::setAnimationProgress(qreal progress)
{
    m_animationProgress = qBound(0.0, progress, 1.0);
    prepareGeometryChange();
    update();
}

void GraphEdge::paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*)
{
    QPointF m_sourcePoint = m_source->getCenterPos();
    QPointF m_destPoint = m_dest->getCenterPos();

    QPointF mid = (m_sourcePoint + m_destPoint) / 2;
    QPointF ctrl = mid;

    qreal dx = m_destPoint.x() - m_sourcePoint.x();
    qreal dy = m_destPoint.y() - m_sourcePoint.y();
    qreal len = sqrt(dx*dx + dy*dy);
    if (len > 0) {
        qreal offset = 15 * (1.0 - qMin(len / 300.0, 1.0));
        ctrl.setX(mid.x() - dy / len * offset);
        ctrl.setY(mid.y() + dx / len * offset);
    }

    QPainterPath fullPath;
    fullPath.moveTo(m_sourcePoint);
    fullPath.quadTo(ctrl, m_destPoint);

    // 构建实际要绘制的路径（根据动画进度截断）
    QPainterPath drawPath;
    if (m_animationProgress < 1.0) {
        int steps = 30;
        int drawSteps = qMax(1, static_cast<int>(steps * m_animationProgress));
        drawPath.moveTo(m_sourcePoint);
        for (int i = 1; i <= drawSteps; ++i) {
            qreal t = static_cast<qreal>(i) / steps;
            QPointF pt = fullPath.pointAtPercent(t);
            drawPath.lineTo(pt);
        }
    } else {
        drawPath = fullPath;
    }

    QColor lineColor;
    if (m_relevance > 0.9) lineColor = QColor("#38bdf8");
    else if (m_relevance > 0.8) lineColor = QColor("#34d399");
    else lineColor = QColor("#64748b");

    // 发光底层
    painter->setPen(QPen(lineColor, 5, Qt::SolidLine, Qt::RoundCap));
    painter->setOpacity(0.15);
    painter->drawPath(drawPath);

    // 主线
    painter->setPen(QPen(lineColor, 1.5 + m_relevance * 2, Qt::SolidLine, Qt::RoundCap));
    painter->setOpacity(0.7);
    painter->drawPath(drawPath);

    painter->setOpacity(1.0);
}
