#ifndef WORDGRAPHVIEW_H
#define WORDGRAPHVIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QMouseEvent>
#include <QVariantAnimation>
#include "WordEntry.h"

class GraphNode;
class GraphEdge;

class WordGraphView : public QGraphicsView
{
    Q_OBJECT

public:
    explicit WordGraphView(QWidget* parent = nullptr);
    void displayWord(const WordEntry& entry);
    void displayRelatedWords(const QString& centerWord,
                             const QList<GraphRelation>& related);
    void clearGraph();

signals:
    void wordClicked(const QString& word, QPointF scenePos);

protected:
    void resizeEvent(QResizeEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

private:
    void startEdgeFirstAnimation();
    void animateNodeToCenter(GraphNode* node);

    QGraphicsScene* m_scene;
    GraphNode* m_centerNode = nullptr;
    QVector<GraphNode*> m_nodes;
    QVector<GraphEdge*> m_edges;
    int m_animGeneration = 0;
    QVariantAnimation* m_transitionAnim = nullptr;
};

#endif
