#ifndef WORDGRAPHVIEW_H
#define WORDGRAPHVIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QMouseEvent>
#include "WordEntry.h"

// 前向声明，避免头文件循环包含
class GraphNode;
class GraphEdge;

class WordGraphView : public QGraphicsView
{
    Q_OBJECT

public:
    explicit WordGraphView(QWidget* parent = nullptr);
    void displayWord(const WordEntry& entry);
    void clearGraph();

signals:
    void wordClicked(const QString& word);
    void wordDoubleClicked(const QString& word);

protected:
    void resizeEvent(QResizeEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

private slots:
    void onNodeClicked();

private:
    void animateLayout();

    QGraphicsScene* m_scene;
    GraphNode* m_centerNode = nullptr;
    QVector<GraphNode*> m_nodes;
    QVector<GraphEdge*> m_edges;
    QPoint m_lastMousePos;
};

#endif // WORDGRAPHVIEW_H
