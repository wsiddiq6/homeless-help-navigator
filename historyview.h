#ifndef HISTORYVIEW_H
#define HISTORYVIEW_H

#include <QWidget>

namespace Ui {
class HistoryView;
}

class HistoryView : public QWidget
{
    Q_OBJECT

public:
    explicit HistoryView(QWidget *parent = nullptr);
    ~HistoryView();

    void refreshHistory();

private slots:
    void onViewReceiptClicked();
    void onExportClicked();

private:
    Ui::HistoryView *ui;
    QString generateImpactVisualization(double total, int peopleFed);
};

#endif // HISTORYVIEW_H
