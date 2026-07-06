#ifndef GRAPHNODE_H
#define GRAPHNODE_H

#include <QGraphicsItem>
#include <QPainter>

class GraphNode : public QGraphicsItem
{
public:
    enum NodeType { Center, Synonym, Antonym, FormSimilar, Semantic };

    GraphNode(const QString& word, NodeType type, double relevance, QGraphicsItem* parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

    QString getWord() const { return m_word; }
    NodeType getType() const { return m_type; }
    double getRelevance() const { return m_relevance; }
    void setPosition(const QPointF& pos);
    QPointF getCenterPos() const;

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override;

private:
    QString m_word;
    NodeType m_type;
    double m_relevance;
    QColor m_color;
    qreal m_radius;
    bool m_hovered = false;
};

#endif // GRAPHNODE_H
