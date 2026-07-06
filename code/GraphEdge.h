#ifndef GRAPHEDGE_H
#define GRAPHEDGE_H

#include <QGraphicsItem>

class GraphNode;

class GraphEdge : public QGraphicsItem
{
public:
    GraphEdge(GraphNode* source, GraphNode* dest, double relevance, QGraphicsItem* parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    void setAnimationProgress(qreal progress);   // 0.0 ~ 1.0
    GraphNode* source() const { return m_source; }
    GraphNode* dest() const { return m_dest; }

private:
    GraphNode* m_source;
    GraphNode* m_dest;
    double m_relevance;
    qreal m_animationProgress = 1.0;  // 默认完全绘制
};

#endif
