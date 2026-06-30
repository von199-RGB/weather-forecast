#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QContextMenuEvent>
#include <QMenu>
#include <QMouseEvent>
#include <QPoint>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>
#include <QObject>
#include <QMessageBox>

#include <weatherdata.h>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

protected:
    //重写父类的方法
    void contextMenuEvent(QContextMenuEvent *event);
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

    //获取天气数据
    void getWeatherInfo(QString cityName);
    void parseJson(QByteArray& byteArray);
    void updateUI();

    //重写父类的eventfilter方法
    bool eventFilter(QObject* watched, QEvent* event);

    //绘制高低温曲线
    void paintHighCurve();
    void paintLowCurve();

private slots:
    void on_btnSearch_clicked();

private:
    void onReplied(QNetworkReply* reply);

private:
    //右键退出和窗口移动
    QMenu* mExitMenu;   // 右键退出的菜单
    QAction* mExitAct;  // 退出的行为
    QPoint mOffset;     // 窗口移动时，鼠标左上角的偏移

    //Http 请求
    QNetworkAccessManager* mNetAccessManager;

    Today mToday;
    Day mDay[6];

    //右侧第二区的 链表
    QList<QLabel*> mWeekList;
    QList<QLabel*> mDateList;
    QList<QLabel*> mTypeList;
    QList<QLabel*> mTypeIconList;
    QList<QLabel*> mAqiList;
    QList<QLabel*> mFxList;
    QList<QLabel*> mFlList;

    QMap<QString, QString> mTypeMap;






};

#endif // MAINWINDOW_H
