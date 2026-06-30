#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <weathertool.h>

#include <QJsonParseError>
#include <QJsonObject>
#include <QJsonArray>
#include <QPainter>

#define INCREMENT  3  //温度每升高/降低1°， Y轴坐标的增量
#define POINT_PADIUS  3 //曲线描点的大小
#define TEXT_OFFSET_X 5
#define TEXT_OFFSET_Y 10

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowFlag(Qt::FramelessWindowHint); //无边框
    //修改字体颜色与圆角
    ui->centralwidget->setStyleSheet("QLabel { color:  rgb(255, 255, 255); }");
    ui->todayFrame->setStyleSheet(
        "background-color: rgb(85, 170, 255);"
        "border-radius: 5px;"
        );
    ui->forcastWidget->setStyleSheet("border-radius: 3px;");

    mExitMenu = new QMenu(this);//创建右键菜单
    mExitAct = new QAction();
    mExitAct->setText("退出");
    mExitAct->setIcon(QIcon(":/res/close.png"));
    mExitMenu->addAction(mExitAct);//将刚刚创建的退出功能添加到右键菜单
    connect(mExitAct, QOverload<bool>::of(&QAction::triggered), this, [=]{
        qApp->exit(0);
    });

    //设置搜索框 字符
    ui->leCity->setPlaceholderText("城市名");


    //网络访问管理
    mNetAccessManager = new QNetworkAccessManager(this);
    connect(mNetAccessManager,      &QNetworkAccessManager::finished,
            this,                   &MainWindow::onReplied);

    // getWeatherInfo("101010100");//北京
    // getWeatherInfo("101280101");//广州
    // getWeatherInfo("101200101");//武汉
    getWeatherInfo("武汉");

    // 设置顶层窗口自己的背景图
    setObjectName("mainWindow");
    setStyleSheet("#mainWindow { background-image: url(:/res/background.png); }");

    //将控件添加到控件数组
    mWeekList << ui->lblWeek0 << ui->lblWeek1 << ui->lblWeek2 << ui->lblWeek3 << ui->lblWeek4 << ui->lblWeek5;
    mDateList << ui->lblDate0 << ui->lblDate1 << ui->lblDate2 << ui->lblDate3 << ui->lblDate4 << ui->lblDate5;
    mTypeList << ui->lblType0 << ui->lblType1 << ui->lblType2 << ui->lblType3 << ui->lblType4 << ui->lblType5;
    mTypeIconList << ui->lblTypeIcon0 << ui->lblTypeIcon1 << ui->lblTypeIcon2 << ui->lblTypeIcon3 << ui->lblTypeIcon4 << ui->lblTypeIcon5;
    mAqiList << ui->lblAqi0 << ui->lblAqi1 << ui->lblAqi2 << ui->lblAqi3 << ui->lblAqi4 << ui->lblAqi5;
    mFxList << ui->lblFx0 << ui->lblFx1 << ui->lblFx2 << ui->lblFx3 << ui->lblFx4 << ui->lblFx5;
    mFlList << ui->lblFl0 << ui->lblFl1 << ui->lblFl2 << ui->lblFl3 << ui->lblFl4 << ui->lblFl5;

// #if 0
    mTypeMap.insert("暴雪", ":res/type/BaoXue.png");
    mTypeMap.insert("暴雨", ":res/type/BaoYu.png");
    mTypeMap.insert("暴雨到大暴雨", ":res/type/BaoYuDaoDaBaoYu.png");
    mTypeMap.insert("大暴雨", ":res/type/DaBaoYu.png");
    mTypeMap.insert("大暴雨到特大暴雨", ":res/type/DaBaoYuDaoTeDaBaoYu.png");
    mTypeMap.insert("大到暴雪", ":res/type/DaDaoBaoXue.png");
    mTypeMap.insert("大到暴雨", ":res/type/DaDaoBaoYu.png");
    mTypeMap.insert("大雪", ":res/type/DaXue.png");
    mTypeMap.insert("大雨", ":res/type/DaYu.png");
    mTypeMap.insert("冻雨", ":res/type/DongYu.png");
    mTypeMap.insert("多云", ":res/type/DuoYun.png");
    mTypeMap.insert("浮沉", ":res/type/FuChen.png");
    mTypeMap.insert("雷阵雨", ":res/type/LeiZhenYu.png");
    mTypeMap.insert("雷阵雨伴有冰雹", ":res/type/LeiZhenYuBanYouBingBao.png");
    mTypeMap.insert("霾", ":res/type/Mai.png");
    mTypeMap.insert("强沙尘暴", ":res/type/QiangShaChenBao.png");
    mTypeMap.insert("晴", ":res/type/Qing.png");
    mTypeMap.insert("沙尘暴", ":res/type/ShaChenBao.png");
    mTypeMap.insert("特大暴雨", ":res/type/TeDaBaoYu.png");
    mTypeMap.insert("undefined", ":res/type/undefined.png");
    mTypeMap.insert("雾", ":res/type/Wu.png");
    mTypeMap.insert("小到中雪", ":res/type/XiaoDaoZhongXue.png");
    mTypeMap.insert("小到中雨", ":res/type/XiaoDaoZhongYu.png");
    mTypeMap.insert("小雪", ":res/type/XiaoXue.png");
    mTypeMap.insert("小雨", ":res/type/XiaoYu.png");
    mTypeMap.insert("雪", ":res/type/Xue.png");
    mTypeMap.insert("扬沙", ":res/type/YangSha.png");
    mTypeMap.insert("阴", ":res/type/Yin.png");
    mTypeMap.insert("雨", ":res/type/Yu.png");
    mTypeMap.insert("雨夹雪", ":res/type/YuJiaXue.png");
    mTypeMap.insert("阵雪", ":res/type/ZhenXue.png");
    mTypeMap.insert("阵雨", ":res/type/ZhenYu.png");
    mTypeMap.insert("中到大雪", ":res/type/ZhongDaoDaXue.png");
    mTypeMap.insert("中到大雨", ":res/type/ZhongDaoDaYu.png");
    mTypeMap.insert("中雪", ":res/type/ZhongXue.png");
    mTypeMap.insert("中雨", ":res/type/ZhongYu.png");
    mTypeMap.insert("中到大雨", ":res/type/ZhongDaoDaYu.png");
    mTypeMap.insert("中雪", ":res/type/ZhongXue.png");
    mTypeMap.insert("中雨", ":res/type/ZhongYu.png");
// #endif
    //添加事件过滤器
    ui->lblHighCurve->installEventFilter(this);
    ui->lblLowCurve->installEventFilter(this);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::contextMenuEvent(QContextMenuEvent *event)
{
    //在当前位置弹出菜单
    mExitMenu->exec(QCursor::pos());
    event->accept();
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    //记录拖动起点
    mOffset = event->globalPos() - this->pos();
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    //鼠标左键按住
    this->move(event->globalPos() - mOffset);
}

void MainWindow::getWeatherInfo(QString cityName)
{
    QString cityCode = WeatherTool::getCityCode(cityName);
    if (cityCode.isEmpty()) {
        QMessageBox::warning(this, "天气", "请检查输入是否正确！", QMessageBox::Ok);
        return;
    }
    // qDebug() << "cityCode" <<cityCode;
    QUrl url("http://t.weather.itboy.net/api/weather/city/" + cityCode);
    mNetAccessManager->get(QNetworkRequest(url));
}

void MainWindow::parseJson(QByteArray &byteArray)
{
    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(byteArray, &err);
    if(err.error != QJsonParseError::NoError) {
        qDebug() << "json文件 格式错误";
        return;
    }

    QJsonObject rootObj = doc.object();


    //解析日期和城市
    mToday.date = rootObj.value("date").toString();
    mToday.city = rootObj.value("cityInfo").toObject().value("city").toString();

    //解析 yesterday
    QJsonObject objData = rootObj.value("data").toObject();

    QJsonObject objYesterday = objData.value("yesterday").toObject();

    mDay[0].week = objYesterday.value("week").toString();
    mDay[0].date = objYesterday.value("ymd").toString();
    mDay[0].type = objYesterday.value("type").toString();

    QString s;

    s = objYesterday.value("high").toString().split(" ").value(1); //18°
    if (!s.isEmpty()) {
        s = s.left(s.length() - 1);
        mDay[0].high = s.toInt();
    }

    s = objYesterday.value("low").toString().split(" ").value(1); //18°
    if (!s.isEmpty()) {
        s = s.left(s.length() - 1);
        mDay[0].low = s.toInt();
    }

    //风向风力
    mDay[0].fx = objYesterday.value("fx").toString();
    mDay[0].fl = objYesterday.value("fl").toString();

    //污染指数
    mDay[0].aqi = objYesterday.value("aqi").toDouble();

    //3.解析forcast中5天的数据
    QJsonArray forecastArr = objData.value("forecast").toArray();
    int forecastDays = qMin(forecastArr.size(), 5);

    for(int i = 0; i < forecastDays; i++) {
        QJsonObject objForecast = forecastArr[i].toObject();
        mDay[i+1].week = objForecast.value("week").toString();
        mDay[i+1].date = objForecast.value("ymd").toString();
        mDay[i+1].type = objForecast.value("type").toString();

        QString s;

        s = objForecast.value("high").toString().split(" ").value(1);
        if (!s.isEmpty()) {
            s = s.left(s.length() - 1);
            mDay[i+1].high = s.toInt();
        }

        s = objForecast.value("low").toString().split(" ").value(1);
        if (!s.isEmpty()) {
            s = s.left(s.length() - 1);
            mDay[i+1].low = s.toInt();
        }

        //风向风力
        mDay[i+1].fx = objForecast.value("fx").toString();
        mDay[i+1].fl = objForecast.value("fl").toString();

        //污染指数
        mDay[i+1].aqi = objForecast.value("aqi").toDouble();
    }

    //4.解析今天的数据
    mToday.ganmao = objData.value("ganmao").toString();
    mToday.shidu = objData.value("shidu").toString();
    mToday.pm25 = objData.value("pm25").toDouble();
    mToday.quality = objData.value("quality").toString();
    mToday.wendu = objData.value("wendu").toString().toDouble();

    //5 mToday
    mToday.type = mDay[1].type;
    mToday.fx = mDay[1].fx;
    mToday.fl = mDay[1].fl;
    mToday.high = mDay[1].high;
    mToday.low = mDay[1].low;

    //6.1 更新文本与图标
    updateUI();

    //6.2 更新温度曲线
    ui->lblHighCurve->update();
    ui->lblLowCurve->update();


}

void MainWindow::updateUI()
{
    //1，显示日期与城市
    ui->lblDate->setText(QDateTime::fromString(mToday.date, "yyyyMMdd").toString("yyyy/MM/dd") +" " + mDay[1].week);
    ui->lblCity->setText(mToday.city);
    //2,更新今天
    // ui->lblTypeIcon->setPixmap(mTypeMap[mToday.type]);
    // ui->lblTypeIcon->setPixmap(QPixmap(":/image.png").scaled(100, 100, Qt::KeepAspectRatio));

    ui->lblTypeIcon->setScaledContents(true);  // 开启自动缩放内容
    ui->lblTypeIcon->setPixmap(mTypeMap.value(mToday.type));

    ui->lblWenDu->setText(QString::number(mToday.wendu) + "°");
    ui->lblTemp->setText(mToday.type);
    ui->lbllowHigh->setText(QString::number(mToday.low) + "~" + QString::number(mToday.high) + "℃");
    ui->lblGanMao->setText("感冒指数  " + mToday.ganmao);
    ui->lblWindFx->setText(mToday.fx);
    ui->lblWindFl->setText(mToday.fl);
    ui->lblPM25->setText(QString::number(mToday.pm25));
    ui->lblShiDu->setText(mToday.shidu);
    ui->lblQuality->setText(mToday.quality);

    //3，更新六天
    for(int i = 0; i<6; i++) {
        mWeekList[i]->setText("周" + mDay[i].week.right(1));
        ui->lblWeek0->setText("昨天");
        ui->lblWeek1->setText("今天");
        ui->lblWeek2->setText("明天");
        //年月日
        QStringList ymdList = mDay[i].date.split("-");
        mDateList[i]->setText(ymdList[1] + "/" + ymdList[2]);

        mTypeList[i]->setText(mDay[i].type);
        mTypeIconList[i]->setPixmap(mTypeMap[mDay[i].type]);

        // qDebug() << "aqi" <<mDay[i].aqi;

        if(mDay[i].aqi >= 0 && mDay[i].aqi<= 50) {
            mAqiList[i]->setText("优");
            mAqiList[i]->setStyleSheet("background-color: rgb(121, 184, 0);");
        } else if (mDay[i].aqi > 50 && mDay[i].aqi<= 100) {
            mAqiList[i]->setText("良");
            mAqiList[i]->setStyleSheet("background-color: rgb(255, 187, 23);");
        } else if (mDay[i].aqi > 100 && mDay[i].aqi<= 150) {
            mAqiList[i]->setText("轻度");
            mAqiList[i]->setStyleSheet("background-color: rgb(255, 87, 97);");
        } else if (mDay[i].aqi > 150 && mDay[i].aqi<= 200) {
            mAqiList[i]->setText("中度");
            mAqiList[i]->setStyleSheet("background-color: rgb(235, 17, 27);");
        } else if (mDay[i].aqi > 200 && mDay[i].aqi<= 250) {
            mAqiList[i]->setText("重度");
            mAqiList[i]->setStyleSheet("background-color: rgb(170, 0, 0);");
        } else if (mDay[i].aqi > 250 && mDay[i].aqi<= 300) {
            mAqiList[i]->setText("严重");
            mAqiList[i]->setStyleSheet("background-color: rgb(110, 0, 0);");
        }

        mFxList[i]->setText(mDay[i].fx);
        mFlList[i]->setText(mDay[i].fl);

    }

}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if(watched == ui->lblHighCurve && event->type() == QEvent::Paint) {
        paintHighCurve();
    }
    if(watched == ui->lblLowCurve && event->type() == QEvent::Paint) {
        paintLowCurve();
    }
    return QWidget::eventFilter(watched, event);
}

//绘制图表
void MainWindow::paintHighCurve()
{
    QPainter painter(ui->lblHighCurve);

    //抗锯齿
    painter.setRenderHint(QPainter::Antialiasing, true);

    // 获取x
    // int pointX[6] = {0};
    // for(int i=0; i < 6; i++) {
    //     pointX[i] = mWeekList[i]->pos().x() + mWeekList[i]->width()/2;
    // }
    // QRect parentRect = ui->widgetRect->rect();
    // QPoint parentPoint = parentRect.topLeft();
    QRect rectHighCurve = ui->lblHighCurve->rect();
    QPoint pointHighCurve = rectHighCurve.topLeft();
    int pointX[6] = {0};
    for(int i=0; i<6; i++) {
        pointX[i] = pointHighCurve.x() + 28 + i * 56;
    }

    //获取y
    int tempSum = 0;
    int tempAverage = 0;
    for(int i = 0; i<6; i++) {
        tempSum += mDay[i].high;
    }
    tempAverage = tempSum / 6;

    //
    int pointY[6] = {0};
    int yCenter = ui->lblHighCurve->height()/2;
    for(int i = 0; i<6; i++) {
        pointY[i] = yCenter - ((mDay[i].high-tempAverage) * INCREMENT);
        qDebug() << "pointY[" << i << "] =" << pointY[i];
    }

    //开始绘制 点
    QPen pen = painter.pen();
    pen.setWidth(1);
    pen.setColor(QColor(255, 170, 0));
    painter.setPen(pen);
    painter.setBrush(QColor(255, 170, 0));

    for(int i=0; i<6; i++) {
        painter.drawEllipse(QPoint(pointX[i], pointY[i]), POINT_PADIUS, POINT_PADIUS);

    //温度显示
        painter.drawText(pointX[i]-TEXT_OFFSET_X,pointY[i]-TEXT_OFFSET_Y, QString::number(mDay[i].high) + "°");
    }

    //绘制线 连接点
    for(int i=0; i<5; i++) {
        if(i == 0) {
            pen.setStyle(Qt::DotLine);
            painter.setPen(pen);
        } else {
            pen.setStyle(Qt::SolidLine);
            painter.setPen(pen);
        }
        painter.drawLine(pointX[i],pointY[i],pointX[i+1],pointY[i+1]);
    }
}

void MainWindow::paintLowCurve()
{
    QPainter painter(ui->lblLowCurve);

    //抗锯齿
    painter.setRenderHint(QPainter::Antialiasing, true);

    // 获取x
    QRect rectLowCurve = ui->lblLowCurve->rect();
    QPoint pointLowCurve = rectLowCurve.topLeft();
    int pointX[6] = {0};
    for(int i=0; i<6; i++) {
        pointX[i] = pointLowCurve.x() + 28 + i * 56;
    }

    //获取y
    int tempSum = 0;
    int tempAverage = 0;
    for(int i = 0; i<6; i++) {
        tempSum += mDay[i].low;
    }
    tempAverage = tempSum / 6;

    //
    int pointY[6] = {0};
    int yCenter = ui->lblLowCurve->height()/2;
    for(int i = 0; i<6; i++) {
        pointY[i] = yCenter - ((mDay[i].low-tempAverage) * INCREMENT);
        qDebug() << "pointY[" << i << "] =" << pointY[i];
    }

    //开始绘制 点
    QPen pen = painter.pen();
    pen.setWidth(1);
    pen.setColor(QColor(0, 255, 255));
    painter.setPen(pen);
    painter.setBrush(QColor(0, 255, 255));

    for(int i=0; i<6; i++) {
        painter.drawEllipse(QPoint(pointX[i], pointY[i]), POINT_PADIUS, POINT_PADIUS);

        //温度显示
        painter.drawText(pointX[i]-TEXT_OFFSET_X,pointY[i]-TEXT_OFFSET_Y, QString::number(mDay[i].low) + "°");
    }

    //绘制线 连接点
    for(int i=0; i<5; i++) {
        if(i == 0) {
            pen.setStyle(Qt::DotLine);
            painter.setPen(pen);
        } else {
            pen.setStyle(Qt::SolidLine);
            painter.setPen(pen);
        }
        painter.drawLine(pointX[i],pointY[i],pointX[i+1],pointY[i+1]);
    }
}

void MainWindow::onReplied(QNetworkReply *reply)
{
    // qDebug() << "onReplied success";
    int status_code;
    status_code = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

    if(reply->error()!= QNetworkReply::NoError || status_code != 200) {
        // qDebug() << reply->errorString().toLatin1().data();
        QMessageBox::warning(this, "天气", "请求数据失败", QMessageBox::Ok);
    } else {
        QByteArray byteArray = reply->readAll();
        //qDebug() << "read all:" << byteArray.data();
        parseJson(byteArray);
    }
    reply->deleteLater();


}

void MainWindow::on_btnSearch_clicked()
{
    QString cityName = ui->leCity->text();
    getWeatherInfo(cityName);
}

