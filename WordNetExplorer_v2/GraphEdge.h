#ifndef GRAPHEDGE_H
#define GRAPHEDGE_H

#include <QGraphicsItem>

// 前向声明
class GraphNode;

class GraphEdge : public QGraphicsItem
{
public:
    GraphEdge(GraphNode* source, GraphNode* dest, double relevance, QGraphicsItem* parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;
    void updatePosition();

private:
    GraphNode* m_source;
    GraphNode* m_dest;
    double m_relevance;
    QPointF m_sourcePoint;
    QPointF m_destPoint;
};

#endif // GRAPHEDGE_H
