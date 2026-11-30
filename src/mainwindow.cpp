#include "mainwindow.hpp"
#include "algorithms.hpp"
#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDateTime>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFont>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPainter>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QSignalBlocker>
#include <QStringList>
#include <QStyle>
#include <QSpinBox>
#include <QStackedWidget>
#include <QTableWidget>
#include <QTextEdit>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>
#include <QElapsedTimer>
#include <QRandomGenerator>
#include <QTextStream>
#include <QGraphicsDropShadowEffect>
#include <algorithm>
#include <cmath>
#include <functional>
#include <numeric>
#include <random>
#include <sstream>

namespace {
const QString BG="#0a1220", PANEL="#111e30", PANEL2="#17263b", TEXT="#ebf4ff", MUTED="#91a5bd";
const QString GREEN="#3be0b8", BLUE="#62adff", AMBER="#ffca73", RED="#fb7d83";
QLabel* label(const QString& content,int pt=10,bool bold=false,const QString& color=TEXT) {
    auto* l=new QLabel(content);
    l->setWordWrap(true);l->setStyleSheet(QString("color:%1; font-size:%2pt; font-weight:%3; background:transparent;")
        .arg(color).arg(pt).arg(bold?700:400));return l;
}
QPushButton* button(const QString& text,bool primary=false){
    auto* b=new QPushButton(text);b->setCursor(Qt::PointingHandCursor);b->setMinimumHeight(37);
    b->setProperty("primary",primary);return b;
}
QWidget* card(QLayout* content=nullptr){
    auto* w=new QFrame();w->setObjectName("card");
    if(content)w->setLayout(content);
    return w;
}
QVBoxLayout* column(int gap=12,int margin=19){
    auto* l=new QVBoxLayout();l->setSpacing(gap);l->setContentsMargins(margin,margin,margin,margin);return l;
}
QHBoxLayout* row(int gap=12,int margin=0){
    auto* l=new QHBoxLayout();l->setSpacing(gap);l->setContentsMargins(margin,margin,margin,margin);return l;
}
QTableWidget* tableWidget(const QStringList& headers){
    auto* t=new QTableWidget(0,headers.size());t->setHorizontalHeaderLabels(headers);
    t->setAlternatingRowColors(true);t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setSelectionMode(QAbstractItemView::SingleSelection);t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->verticalHeader()->hide();t->horizontalHeader()->setStretchLastSection(true);
    t->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    t->setMinimumHeight(240);t->setShowGrid(false);t->setSortingEnabled(false);
    return t;
}
void setCell(QTableWidget* t,int r,int c,const QString& str,const QString& color=""){
    auto* item=new QTableWidgetItem(str);
    if(!color.isEmpty())item->setForeground(QColor(color));
    t->setItem(r,c,item);
}
QWidget* scrollPage(QVBoxLayout*& content){
    auto* sc=new QScrollArea();sc->setWidgetResizable(true);sc->setFrameShape(QFrame::NoFrame);
    sc->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    auto* inner=new QWidget();inner->setObjectName("pageRoot");
    content=new QVBoxLayout(inner);content->setContentsMargins(6,6,14,16);content->setSpacing(17);
    sc->setWidget(inner);return sc;
}
QString policyName(restaurant::KitchenPolicy p){
    switch(p){case restaurant::KitchenPolicy::FIFO:return "FIFO";
        case restaurant::KitchenPolicy::ShortestJobFirst:return "Shortest Job First";
        case restaurant::KitchenPolicy::Priority:return "Priority Queue";}
    return "";
}
QString seatName(restaurant::SeatPolicy p){return p==restaurant::SeatPolicy::BestFitMatching?"Bipartite Match":"First Fit Greedy";}
QString stateColor(const QString& status){
    if(status=="Seated"||status=="Served"||status=="Completed")return GREEN;
    if(status=="Waiting"||status=="Queued")return AMBER;
    if(status=="Cooking"||status=="Ready")return BLUE;
    return MUTED;
}
QString asQString(const std::string& s){return QString::fromStdString(s);}
QString cleanCSV(const QString& in){QString t=in;t.replace('"',"\"\"");return "\""+t+"\"";}
QString csvField(const QString& line,int column){
    QStringList fields;QString cur;bool quotes=false;
    for(int i=0;i<line.size();++i){const QChar c=line[i];
        if(c=='"'){if(quotes&&i+1<line.size()&&line[i+1]=='"'){cur+='"';++i;}else quotes=!quotes;}
        else if(c==','&&!quotes){fields<<cur;cur.clear();}
        else cur+=c;
    }fields<<cur;return column<fields.size()?fields[column].trimmed():QString();
}
}

class BarChart : public QWidget {
public:
    explicit BarChart(QWidget* parent=nullptr):QWidget(parent){setMinimumHeight(200);}
    void setBars(const QVector<QPair<QString,double>>& bars,const QString& units=""){
        bars_=bars;units_=units;update();
    }
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);p.setRenderHint(QPainter::Antialiasing);
        p.fillRect(rect(),QColor(PANEL));
        if(bars_.isEmpty()){p.setPen(QColor(MUTED));p.drawText(rect(),Qt::AlignCenter,"Run the simulation to see results");return;}
        const qreal left=118,right=70,top=13,bottom=10;
        const qreal available=std::max(80.,height()-top-bottom);
        qreal maxVal=1;for(auto& b:bars_)maxVal=std::max(maxVal,(qreal)b.second);
        qreal slot=available/bars_.size();
        for(int i=0;i<bars_.size();++i){
            const auto& entry=bars_[i];const qreal y=top+i*slot+slot*.23;
            const qreal bh=std::min(27.,slot*.54);
            p.setPen(QColor(MUTED));p.setFont(QFont("Segoe UI",9));
            p.drawText(QRectF(5,y-2,left-12,bh+4),Qt::AlignRight|Qt::AlignVCenter,entry.first);
            p.setPen(Qt::NoPen);p.setBrush(QColor(PANEL2));
            QRectF track(left,y,width()-left-right,bh);p.drawRoundedRect(track,bh/2,bh/2);
            const qreal full=std::max(0.,entry.second/maxVal)*track.width();
            QColor color=(i%3==0)?QColor(GREEN):(i%3==1)?QColor(BLUE):QColor(AMBER);
            p.setBrush(color);p.drawRoundedRect(QRectF(left,y,full,bh),bh/2,bh/2);
            p.setPen(QColor(TEXT));p.drawText(QRectF(width()-right+6,y-2,right-9,bh+4),
                 Qt::AlignLeft|Qt::AlignVCenter,QString::number(entry.second,'f',entry.second<10?1:0)+units_);
        }
    }
private:
    QVector<QPair<QString,double>>bars_;
    QString units_;
};

class FloorCanvas : public QWidget {
public:
    explicit FloorCanvas(QWidget* parent=nullptr):QWidget(parent){setMinimumSize(680,480);}
    void setTables(const std::vector<restaurant::Table>& tables,int route){tables_=tables;route_=route;update();}
    std::function<void(int)> onTableClicked;
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);p.setRenderHint(QPainter::Antialiasing);
        p.fillRect(rect(),QColor("#0d192a"));
        // Design coordinate system independent from window width; keep floorplan stable.
        qreal sx=width()/790.,sy=height()/570.;p.scale(sx,sy);
        p.setPen(QPen(QColor("#25394f"),2,Qt::DashLine));
        for(int x=10;x<790;x+=35)p.drawLine(x,0,x,570);
        for(int y=10;y<570;y+=35)p.drawLine(0,y,790,y);
        p.setPen(Qt::NoPen);
        p.setBrush(QColor("#21354a"));p.drawRoundedRect(QRectF(14,18,755,63),12,12);
        p.setBrush(QColor("#334e68"));p.drawRoundedRect(QRectF(280,23,225,52),9,9);
        p.setPen(QColor("#dcecff"));p.setFont(QFont("Segoe UI",13,QFont::Bold));
        p.drawText(QRectF(280,23,225,52),Qt::AlignCenter,"KITCHEN  /  PASS");
        p.setFont(QFont("Segoe UI",10));p.setPen(QColor("#7191a9"));
        p.drawText(QRectF(28,35,180,33),Qt::AlignCenter,"SERVICE COUNTER");
        p.drawText(QRectF(575,35,175,33),Qt::AlignCenter,"ORDER DISPLAY");
        p.setBrush(QColor("#1d3046"));p.setPen(Qt::NoPen);
        p.drawRoundedRect(QRectF(25,87,35,445),10,10);
        p.drawRoundedRect(QRectF(725,87,35,445),10,10);
        p.setPen(QPen(QColor("#55738a"),3,Qt::DashLine));p.drawLine(394,83,394,530);
        for(const auto& t:tables_){
            qreal x=t.x,y=t.y;bool occupied=t.reservationId>=0;
            QColor fill=t.outOfService?QColor("#6b3745"):(occupied?QColor("#1b9478"):QColor("#224466"));
            QColor outline=t.outOfService?QColor(RED):(occupied?QColor(GREEN):QColor(BLUE));
            if(t.id==route_){p.setPen(QPen(QColor(AMBER),4));p.setBrush(Qt::NoBrush);
                p.drawRoundedRect(QRectF(x-8,y-8,137,96),17,17);}
            p.setPen(QPen(outline,1.4));p.setBrush(fill);
            p.drawRoundedRect(QRectF(x,y,121,81),12,12);
            p.setFont(QFont("Segoe UI",12,QFont::Bold));p.setPen(QColor("#f3faff"));
            p.drawText(QRectF(x,y+9,121,29),Qt::AlignCenter,QString("TABLE %1").arg(t.id));
            p.setFont(QFont("Segoe UI",9));p.setPen(QColor("#d0e5f6"));
            QString sub=t.outOfService?"OUT OF SERVICE":occupied?"OCCUPIED":"AVAILABLE";
            p.drawText(QRectF(x,y+35,121,22),Qt::AlignCenter,sub);
            p.setPen(QColor("#a8cadc"));
            p.drawText(QRectF(x,y+55,121,19),Qt::AlignCenter,QString("%1 SEATS").arg(t.seats));
        }
    }
    void mousePressEvent(QMouseEvent* event) override {
        const qreal x=event->pos().x()*790./std::max(1,width());
        const qreal y=event->pos().y()*570./std::max(1,height());
        for(const auto& t:tables_)if(QRectF(t.x,t.y,121,81).contains(x,y)){
            if(onTableClicked)onTableClicked(t.id);break;}
    }
private:
    std::vector<restaurant::Table>tables_;
    int route_=-1;
};

static const char* APP_STYLE=R"QSS(
QMainWindow, QWidget#base, QWidget#pageRoot { background:#0a1220; color:#ebf4ff; }
QWidget { color:#ebf4ff; font-family:'Segoe UI',Arial; font-size:10pt; }
QFrame#sidebar {background:#101b2c;border-right:1px solid #233650;}
QFrame#card {background:#111e30;border:1px solid #21354a;border-radius:13px;}
QFrame#topbar {background:#0d1929;border-bottom:1px solid #21354a;}
QPushButton {background:#203149;color:#d9e9fc;border:1px solid #36506a;border-radius:8px;
  padding:7px 13px;font-weight:600;}
QPushButton:hover {background:#2d4863;border-color:#5686b2;}
QPushButton:pressed {background:#152539;}
QPushButton[primary="true"] {background:#36cfa9;color:#092c2a;border:1px solid #36cfa9;font-weight:700;}
QPushButton[primary="true"]:hover {background:#70f1cf;}
QPushButton#navButton {background:transparent;border:0;color:#a3bbd0;text-align:left;
  border-radius:9px;padding:13px 15px;font-size:10pt;}
QPushButton#navButton:hover {background:#1d3047;color:white;}
QPushButton#navButton[active="true"] {background:#1e3c48;color:#5ef3c9;border-left:3px solid #37e4b6;}
QLabel#value {font-size:23pt;font-weight:800;color:#f2f9ff;}
QLineEdit,QSpinBox,QComboBox,QTextEdit,QPlainTextEdit {background:#0d1a2b;
  color:#eef7ff;border:1px solid #2e4761;border-radius:7px;padding:7px;selection-background-color:#268a89;}
QLineEdit:focus,QSpinBox:focus,QComboBox:focus {border:1px solid #38cfab;}
QComboBox QAbstractItemView {background:#17283d;color:#eef7ff;selection-background-color:#246d79;}
QTableWidget {background:#0e1b2c;alternate-background-color:#132439;color:#eaf2ff;
  border:1px solid #2b415b;border-radius:8px;gridline-color:transparent;selection-background-color:#225975;}
QHeaderView::section {background:#1b3048;color:#bcd0e2;border:0;border-bottom:1px solid #3a5570;
  padding:9px 11px;font-weight:700;}
QTableCornerButton::section {background:#1b3048;}
QScrollBar:vertical {background:#0a1725;width:11px;margin:0;}
QScrollBar::handle:vertical {background:#34516a;border-radius:5px;min-height:30px;}
QScrollBar::add-line:vertical,QScrollBar::sub-line:vertical {height:0;}
QScrollArea {background:transparent;border:0;}
QCheckBox {spacing:8px;}
QToolTip {background:#182c41;color:#eef7ff;border:1px solid #5686b2;padding:5px;}
)QSS";

MainWindow::MainWindow(QWidget* parent):QMainWindow(parent){
    setWindowTitle("RestaurantFlow | Restaurant Reservation & Kitchen Workflow Optimizer - DAA 49");
    setMinimumSize(1060,710);resize(1400,850);
    setStyleSheet(APP_STYLE);
    auto* base=new QWidget();base->setObjectName("base");setCentralWidget(base);
    auto* outer=new QHBoxLayout(base);outer->setContentsMargins(0,0,0,0);outer->setSpacing(0);
    auto* sidebar=new QFrame();sidebar->setObjectName("sidebar");sidebar->setFixedWidth(224);
    auto* sidebarLayout=new QVBoxLayout(sidebar);sidebarLayout->setContentsMargins(13,27,13,17);sidebarLayout->setSpacing(8);
    auto* brand=label("R  /  RESTAURANTFLOW",13,true,GREEN);brand->setContentsMargins(12,0,0,0);
    sidebarLayout->addWidget(brand);
    auto* tiny=label("DAA PROJECT 49  •  C++",8,true,MUTED);tiny->setContentsMargins(12,0,0,27);
    sidebarLayout->addWidget(tiny);
    QStringList names={"Overview","Reservations","Floor & Routing","Kitchen Queue",
                       "DAA Algorithm Lab","Benchmarks","Scenario Report","Project Guide"};
    for(int i=0;i<names.size();++i){auto* b=button("   "+names[i]);b->setObjectName("navButton");
        b->setProperty("active",i==0);b->setMinimumHeight(43);nav_<<b;sidebarLayout->addWidget(b);
        connect(b,&QPushButton::clicked,this,[this,i]{changePage(i);});}
    sidebarLayout->addStretch();
    auto* sidebarBottom=card(column(5,12));
    auto* bl=qobject_cast<QVBoxLayout*>(sidebarBottom->layout());
    bl->addWidget(label("SIMULATION ENGINE",8,true,MUTED));
    bl->addWidget(label("12 tables  /  3 chefs",10,true,TEXT));
    bl->addWidget(label("C++17  •  Qt Widgets",9,false,GREEN));
    sidebarLayout->addWidget(sidebarBottom);
    outer->addWidget(sidebar);
    auto* right=new QWidget();auto* rv=new QVBoxLayout(right);rv->setContentsMargins(0,0,0,0);rv->setSpacing(0);
    auto* top=new QFrame();top->setObjectName("topbar");auto* th=row(12,19);top->setLayout(th);
    auto* heading=column(1,0);pageTitle_=label("Operations Overview",16,true);pageSubtitle_=label("Live operational intelligence",9,false,MUTED);
    heading->addWidget(pageTitle_);heading->addWidget(pageSubtitle_);th->addLayout(heading,1);
    scenarioTag_=label("NORMAL SERVICE",9,true,GREEN);th->addWidget(scenarioTag_);
    clock_=label("T+00:00",12,true,BLUE);th->addWidget(clock_);
    runButton_=button("START",true);th->addWidget(runButton_);
    auto* plus5=button("+5 MIN");th->addWidget(plus5);
    rv->addWidget(top);
    pages_=new QStackedWidget();
    pages_->addWidget(createDashboard());pages_->addWidget(createReservations());
    pages_->addWidget(createFloor());pages_->addWidget(createKitchen());
    pages_->addWidget(createAlgorithms());pages_->addWidget(createBenchmark());
    pages_->addWidget(createReport());pages_->addWidget(createGuide());
    rv->addWidget(pages_,1);outer->addWidget(right,1);
    timer_=new QTimer(this);timer_->setInterval(650);
    connect(timer_,&QTimer::timeout,this,[this]{advance(1);});
    connect(runButton_,&QPushButton::clicked,this,[this]{
        if(timer_->isActive()){timer_->stop();runButton_->setText("START");}
        else {timer_->start();runButton_->setText("PAUSE");}
    });
    connect(plus5,&QPushButton::clicked,this,[this]{advance(5);});
    appendLog("Engine initialized: 12 tables and 3 kitchen stations.");
    refresh();changePage(0);
}
void MainWindow::changePage(int index){
    pages_->setCurrentIndex(index);
    QStringList titles={"Operations Overview","Reservation Center","Restaurant Floor & Shortest Path",
        "Kitchen Workflow","DAA Algorithm Laboratory","Algorithm Benchmarks","Scenario Comparison","Project Guide"};
    QStringList descriptions={"Real-time simulation and capacity monitoring",
        "Bookings, table allocation and matching constraints",
        "Interactive layout, routing and seating availability",
        "Compare FIFO, shortest-job-first and priority scheduling",
        "Run course algorithms with sample and custom inputs",
        "Measure sorting and search execution time",
        "Baseline vs optimized strategies across 3 scenarios",
        "Implementation notes, algorithm mapping and presentation tips"};
    pageTitle_->setText(titles[index]);pageSubtitle_->setText(descriptions[index]);
    for(int i=0;i<nav_.size();++i){nav_[i]->setProperty("active",i==index);
        nav_[i]->style()->unpolish(nav_[i]);nav_[i]->style()->polish(nav_[i]);}
}
QString MainWindow::qtime(int m){return QString("T+%1:%2").arg(m/60,2,10,QChar('0')).arg(m%60,2,10,QChar('0'));}
void MainWindow::appendLog(const QString& s){
    logLines_.prepend(QString("[%1]  %2").arg(qtime(engine_.minute()),s));
    while(logLines_.size()>30)logLines_.removeLast();
    if(log_)log_->setPlainText(logLines_.join("\n"));
}
void MainWindow::advance(int amount){
    const auto before=engine_.metrics();engine_.step(amount);const auto after=engine_.metrics();
    if(after.completed>before.completed)appendLog(QString("%1 parties finished dining and released tables.").arg(after.completed-before.completed));
    if(after.seated>before.seated)appendLog(QString("%1 new parties seated via %2.").arg(after.seated-before.seated).arg(seatName(engine_.seatPolicy())));
    if(after.served>before.served)appendLog(QString("%1 kitchen orders delivered.").arg(after.served-before.served));
    refresh();
}
void MainWindow::resetScenario(){
    timer_->stop();runButton_->setText("START");
    auto sc=static_cast<restaurant::Scenario>(scenarioInput_->currentIndex());
    engine_.setSeatPolicy(static_cast<restaurant::SeatPolicy>(seatPolicy_->currentIndex()));
    engine_.setKitchenPolicy(static_cast<restaurant::KitchenPolicy>(kitchenPolicy_->currentIndex()));
    engine_.reset(sc);
    logLines_.clear();appendLog(QString("Scenario loaded: %1.").arg(asQString(engine_.scenarioName())));
    refresh();
}

QWidget* MainWindow::createDashboard(){
    QVBoxLayout* page=nullptr;auto* root=scrollPage(page);
    auto* controls=card(row(13,17));auto* cl=qobject_cast<QHBoxLayout*>(controls->layout());
    cl->addWidget(label("LOAD SCENARIO",9,true,MUTED));
    scenarioInput_=new QComboBox();scenarioInput_->addItems({"Normal Service","Peak Hour Rush","Capacity Shortage"});
    scenarioInput_->setMinimumWidth(180);cl->addWidget(scenarioInput_);
    auto* reset=button("RESET + LOAD",true);cl->addWidget(reset);
    auto* ten=button("ADVANCE 20 MIN");cl->addWidget(ten);
    cl->addStretch(1);page->addWidget(controls);
    auto* sessionControls=row(11);
    auto* save=button("SAVE SESSION");sessionControls->addWidget(save);
    auto* load=button("LOAD SESSION");sessionControls->addWidget(load);
    sessionControls->addStretch();page->addLayout(sessionControls);
    connect(reset,&QPushButton::clicked,this,[this]{resetScenario();});
    connect(ten,&QPushButton::clicked,this,[this]{advance(20);});
    connect(save,&QPushButton::clicked,this,[this]{saveSession();});
    connect(load,&QPushButton::clicked,this,[this]{loadSession();});
    auto* stats=row(13);
    auto makeStat=[&](const QString& title,const QString& footer,const QString& accent,QLabel*& value){
        auto* v=column(9,17);auto* c=card(v);v->addWidget(label(title,9,true,MUTED));
        value=label("0",23,true,accent);value->setObjectName("value");v->addWidget(value);
        v->addWidget(label(footer,9,false,MUTED));stats->addWidget(c,1);
    };
    makeStat("ACTIVE BOOKINGS","Guests currently seated",GREEN,metricReservations_);
    makeStat("TABLE UTILIZATION","Occupied / usable",BLUE,metricTables_);
    makeStat("AVERAGE WAIT","Across arrived parties",AMBER,metricWait_);
    makeStat("KITCHEN LOAD","Queued + in progress",RED,metricOrders_);
    page->addLayout(stats);
    auto* duo=row(14);
    auto* chartBox=column(12,17);auto* chartCard=card(chartBox);
    chartBox->addWidget(label("OPERATIONAL SNAPSHOT",11,true));
    chartBox->addWidget(label("Live workload distribution",9,false,MUTED));
    dashboardChart_=new BarChart();dashboardChart_->setMinimumHeight(240);
    chartBox->addWidget(dashboardChart_,1);duo->addWidget(chartCard,3);
    auto* highlights=column(12,17);auto* highlightCard=card(highlights);
    highlights->addWidget(label("SYSTEM INSIGHTS",11,true));
    summaryText_=label("",10,false,TEXT);summaryText_->setMinimumHeight(110);
    highlights->addWidget(summaryText_);
    highlights->addStretch();
    auto* navFloor=button("OPEN FLOOR MAP  →");auto* navKitchen=button("OPEN KITCHEN  →");
    highlights->addWidget(navFloor);highlights->addWidget(navKitchen);
    connect(navFloor,&QPushButton::clicked,this,[this]{changePage(2);});
    connect(navKitchen,&QPushButton::clicked,this,[this]{changePage(3);});
    duo->addWidget(highlightCard,2);page->addLayout(duo);
    auto* activity=column(11,17);auto* activityCard=card(activity);
    auto* hd=row();hd->addWidget(label("ACTIVITY FEED",11,true));hd->addStretch();
    hd->addWidget(label("Latest events in simulated time",9,false,MUTED));activity->addLayout(hd);
    log_=new QPlainTextEdit();log_->setReadOnly(true);log_->setMinimumHeight(145);
    activity->addWidget(log_);page->addWidget(activityCard);
    page->addStretch();return root;
}

QWidget* MainWindow::createReservations(){
    QVBoxLayout* page=nullptr;auto* root=scrollPage(page);
    auto* strip=card(row(12,15));auto* sl=qobject_cast<QHBoxLayout*>(strip->layout());
    sl->addWidget(label("SEATING STRATEGY",9,true,MUTED));
    seatPolicy_=new QComboBox();seatPolicy_->addItems({"Max Bipartite Matching (optimized)","First-Fit Greedy (baseline)"});
    sl->addWidget(seatPolicy_);sl->addStretch();
    auto* loadCSV=button("IMPORT CSV");auto* exportCSVBtn=button("EXPORT CSV");
    sl->addWidget(loadCSV);sl->addWidget(exportCSVBtn);page->addWidget(strip);
    connect(seatPolicy_,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](int i){
        engine_.setSeatPolicy(static_cast<restaurant::SeatPolicy>(i));engine_.allocateTables();
        appendLog(QString("Seating policy: %1").arg(seatName(engine_.seatPolicy())));refresh();});
    connect(loadCSV,&QPushButton::clicked,this,[this]{importCSV();});
    connect(exportCSVBtn,&QPushButton::clicked,this,[this]{exportCSV();});
    auto* entry=card(column(11,17));auto* form=qobject_cast<QVBoxLayout*>(entry->layout());
    form->addWidget(label("NEW RESERVATION",11,true));
    auto* rowA=row(13);
    auto* f1=column(4,0);f1->addWidget(label("Guest name",9,false,MUTED));guestInput_=new QLineEdit();guestInput_->setPlaceholderText("e.g. Priya Sharma");f1->addWidget(guestInput_);rowA->addLayout(f1,3);
    auto* f2=column(4,0);f2->addWidget(label("Party size",9,false,MUTED));guestsInput_=new QSpinBox();guestsInput_->setRange(1,16);guestsInput_->setValue(4);f2->addWidget(guestsInput_);rowA->addLayout(f2,1);
    auto* f3=column(4,0);f3->addWidget(label("Arrival minute",9,false,MUTED));arrivalInput_=new QSpinBox();arrivalInput_->setRange(0,4000);f3->addWidget(arrivalInput_);rowA->addLayout(f3,1);
    auto* f4=column(4,0);f4->addWidget(label("Duration (min)",9,false,MUTED));durationInput_=new QSpinBox();durationInput_->setRange(5,240);durationInput_->setValue(30);f4->addWidget(durationInput_);rowA->addLayout(f4,1);
    form->addLayout(rowA);
    auto* rowB=row(12);vipInput_=new QCheckBox("VIP / high priority");rowB->addWidget(vipInput_);
    rowB->addStretch();auto* add=button("+ ADD RESERVATION",true);rowB->addWidget(add);form->addLayout(rowB);
    page->addWidget(entry);
    connect(add,&QPushButton::clicked,this,[this]{
        try{
            int id=engine_.addReservation(guestInput_->text().trimmed().toStdString(),guestsInput_->value(),
                              arrivalInput_->value(),durationInput_->value(),vipInput_->isChecked());
            engine_.allocateTables();appendLog(QString("Reservation R%1 registered for %2.").arg(id).arg(guestInput_->text()));
            guestInput_->clear();refresh();
        }catch(const std::exception& e){QMessageBox::warning(this,"Invalid reservation",e.what());}
    });
    auto* listing=card(column(10,17));auto* ll=qobject_cast<QVBoxLayout*>(listing->layout());
    auto* titleRow=row();titleRow->addWidget(label("RESERVATIONS & ALLOCATIONS",11,true));titleRow->addStretch();
    auto* cancel=button("CANCEL SELECTED");titleRow->addWidget(cancel);ll->addLayout(titleRow);
    resTable_=tableWidget({"ID","Guest","People","Arrives","Duration","Priority","Status","Table","Wait"});
    resTable_->setMinimumHeight(310);ll->addWidget(resTable_);page->addWidget(listing);
    connect(cancel,&QPushButton::clicked,this,[this]{
        int r=resTable_->currentRow();if(r<0||!resTable_->item(r,0))return;
        int id=resTable_->item(r,0)->text().remove('R').toInt();
        if(!engine_.cancelReservation(id))QMessageBox::information(this,"Cannot cancel","This booking has already ended.");
        else appendLog(QString("Reservation R%1 cancelled.").arg(id));refresh();
    });
    page->addStretch();return root;
}

QWidget* MainWindow::createFloor(){
    QVBoxLayout* page=nullptr;auto* root=scrollPage(page);
    auto* actions=card(row(12,16));auto* al=qobject_cast<QHBoxLayout*>(actions->layout());
    al->addWidget(label("DIJKSTRA ROUTE FROM KITCHEN",9,true,MUTED));
    routeInput_=new QComboBox();for(int t=1;t<=12;++t)routeInput_->addItem(QString("Table %1").arg(t),t);
    al->addWidget(routeInput_);auto* routeButton=button("FIND SHORTEST ROUTE",true);
    al->addWidget(routeButton);al->addStretch();page->addWidget(actions);
    auto* mapCard=card(column(9,14));auto* ml=qobject_cast<QVBoxLayout*>(mapCard->layout());
    auto* leg=row(14);leg->addWidget(label("● Available",10,true,BLUE));leg->addWidget(label("● Occupied",10,true,GREEN));
    leg->addWidget(label("● Out of service",10,true,RED));leg->addStretch();
    leg->addWidget(label("Click a table for routing details",9,false,MUTED));ml->addLayout(leg);
    floor_=new FloorCanvas();ml->addWidget(floor_,1);page->addWidget(mapCard);
    auto* routeCard=card(column(9,16));auto* rl=qobject_cast<QVBoxLayout*>(routeCard->layout());
    rl->addWidget(label("ROUTE INSPECTION",11,true));routeInfo_=label("Choose a table to calculate its shortest path.",10,false,MUTED);
    rl->addWidget(routeInfo_);page->addWidget(routeCard);
    connect(routeButton,&QPushButton::clicked,this,[this]{refreshFloor();});
    connect(routeInput_,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](int){refreshFloor();});
    floor_->onTableClicked=[this](int table){routeInput_->setCurrentIndex(table-1);refreshFloor();};
    return root;
}

QWidget* MainWindow::createKitchen(){
    QVBoxLayout* page=nullptr;auto* root=scrollPage(page);
    auto* ctrl=card(row(12,16));auto* cl=qobject_cast<QHBoxLayout*>(ctrl->layout());
    cl->addWidget(label("KITCHEN ALGORITHM",9,true,MUTED));
    kitchenPolicy_=new QComboBox();kitchenPolicy_->addItems({"FIFO / First Come First Served","Shortest Job First","Priority Queue (VIP first)"});
    kitchenPolicy_->setCurrentIndex(2);cl->addWidget(kitchenPolicy_);
    cl->addStretch();cl->addWidget(label("3 chefs   •   non-preemptive dispatch",9,false,GREEN));
    page->addWidget(ctrl);
    connect(kitchenPolicy_,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](int idx){
        engine_.setKitchenPolicy(static_cast<restaurant::KitchenPolicy>(idx));
        appendLog("Kitchen scheduling switched to "+policyName(engine_.kitchenPolicy()));refresh();});
    auto* entry=card(column(12,16));auto* el=qobject_cast<QVBoxLayout*>(entry->layout());
    el->addWidget(label("SEND CUSTOM ORDER TO KITCHEN",11,true));
    auto* fields=row(10);
    auto* guestBox=column(4,0);guestBox->addWidget(label("Seated party",9,false,MUTED));
    orderReservation_=new QComboBox();orderReservation_->setMinimumWidth(160);guestBox->addWidget(orderReservation_);
    fields->addLayout(guestBox,3);
    auto* dishBox=column(4,0);dishBox->addWidget(label("Dish",9,false,MUTED));
    dishInput_=new QLineEdit();dishInput_->setPlaceholderText("e.g. Veg Thali");dishBox->addWidget(dishInput_);
    fields->addLayout(dishBox,3);
    auto* prepBox=column(4,0);prepBox->addWidget(label("Prep min",9,false,MUTED));
    prepInput_=new QSpinBox();prepInput_->setRange(1,240);prepInput_->setValue(12);prepBox->addWidget(prepInput_);
    fields->addLayout(prepBox,1);
    auto* prioBox=column(4,0);prioBox->addWidget(label("Priority 1-5",9,false,MUTED));
    priorityInput_=new QSpinBox();priorityInput_->setRange(1,5);priorityInput_->setValue(2);prioBox->addWidget(priorityInput_);
    fields->addLayout(prioBox,1);el->addLayout(fields);
    auto* enqueue=button("+ ENQUEUE ORDER",true);el->addWidget(enqueue,0,Qt::AlignRight);page->addWidget(entry);
    connect(enqueue,&QPushButton::clicked,this,[this]{
        try{
            int id=orderReservation_->currentData().toInt();
            engine_.addOrder(id,dishInput_->text().trimmed().toStdString(),prepInput_->value(),priorityInput_->value());
            appendLog(QString("New custom kitchen ticket assigned to R%1.").arg(id));dishInput_->clear();refresh();
        }catch(const std::exception& e){QMessageBox::warning(this,"Cannot queue order",e.what());}
    });
    auto* jobCard=card(column(12,16));auto* jl=qobject_cast<QVBoxLayout*>(jobCard->layout());
    auto* jobHeading=row();jobHeading->addWidget(label("LIVE KITCHEN TICKETS",11,true));jobHeading->addStretch();
    auto* step=button("PROCESS +10 MIN");jobHeading->addWidget(step);jl->addLayout(jobHeading);
    ordersTable_=tableWidget({"Ticket","Table","Dish","Priority","Prep","Remaining","State","Chef"});
    ordersTable_->setMinimumHeight(340);jl->addWidget(ordersTable_);page->addWidget(jobCard);
    connect(step,&QPushButton::clicked,this,[this]{advance(10);});
    page->addWidget(label("Dispatch is non-preemptive. Higher-priority orders are selected when a chef becomes free. Ready orders take 2 simulated minutes to serve.",9,false,MUTED));
    return root;
}

QWidget* MainWindow::createAlgorithms(){
    QVBoxLayout* page=nullptr;auto* root=scrollPage(page);
    auto* intro=card(column(11,17));auto* il=qobject_cast<QVBoxLayout*>(intro->layout());
    il->addWidget(label("INTERACTIVE DAA IMPLEMENTATIONS",12,true));
    il->addWidget(label("Each Run button executes a C++17 algorithm. Use sample data or replace the input. All algorithms are implemented from scratch in src/algorithms.cpp.",10,false,MUTED));
    page->addWidget(intro);
    auto* work=card(column(14,18));auto* wl=qobject_cast<QVBoxLayout*>(work->layout());
    auto* pick=row(12);auto* c=column(4,0);c->addWidget(label("Select algorithm",9,false,MUTED));
    algorithmInput_=new QComboBox();algorithmInput_->setMinimumWidth(370);
    auto put=[&](const QString& name,const QString& id){algorithmInput_->addItem(name,id);};
    put("Sorting  •  Merge Sort","merge");put("Sorting  •  Quick Sort","quick");
    put("Search  •  Iterative Binary Search","binary_iter");put("Search  •  Recursive Binary Search","binary_rec");
    put("Divide & Conquer  •  Maximum Subarray","maxsub");
    put("Divide & Conquer  •  Fast Modular Power","power");
    put("Divide & Conquer  •  Celebrity Detection","celebrity");
    put("Divide & Conquer  •  Strassen Multiplication","strassen");
    put("Greedy  •  Activity Selection","activity");
    put("Greedy  •  Interval Partitioning","interval");
    put("Greedy  •  Huffman Encoding","huffman");
    put("Graphs  •  Dijkstra","dijkstra");put("Graphs  •  Prim MST","prim");
    put("Graphs  •  Kruskal MST","kruskal");
    put("Dynamic Programming  •  0/1 Knapsack","knapsack");
    put("Dynamic Programming  •  Matrix-Chain Order","mchain");
    put("Dynamic Programming  •  Longest Common Subsequence","lcs");
    put("Dynamic Programming  •  Optimal BST","obst");
    put("Dynamic Programming  •  Bellman-Ford","bellman");
    put("Dynamic Programming  •  Floyd-Warshall","floyd");
    put("Dynamic Programming  •  Held-Karp TSP","tsp");
    put("Backtracking  •  N-Queens","queens");
    put("Backtracking  •  Subset Sum","subset");
    put("Branch & Bound  •  FIFO Knapsack","bnb_fifo");
    put("Branch & Bound  •  LIFO Knapsack","bnb_lifo");
    put("Branch & Bound  •  Best-Bound Knapsack","bnb_best");
    put("Flow  •  Ford-Fulkerson","flow");
    put("Matching  •  Maximum Bipartite Matching","match");
    put("Number Theory  •  Chinese Remainder Theorem","crt");
    put("String Match  •  Naive Search","naive");
    put("String Match  •  Rabin-Karp","rk");
    put("String Match  •  Finite Automaton","dfa");
    put("String Match  •  KMP","kmp");
    put("Recurrences  •  Master Theorem","master");
    c->addWidget(algorithmInput_);pick->addLayout(c,3);
    auto* run=button("RUN ALGORITHM  ▶",true);pick->addWidget(run,0,Qt::AlignBottom);
    wl->addLayout(pick);
    wl->addWidget(label("Input data",9,false,MUTED));
    algoInput_=new QLineEdit();algoInput_->setPlaceholderText("Numbers separated by commas, e.g. 5, 2, 9, 1, 4");
    wl->addWidget(algoInput_);
    algoHint_=label("",9,false,BLUE);wl->addWidget(algoHint_);
    algorithmOutput_=new QTextEdit();algorithmOutput_->setReadOnly(true);
    algorithmOutput_->setMinimumHeight(350);wl->addWidget(algorithmOutput_);
    page->addWidget(work);
    connect(run,&QPushButton::clicked,this,[this]{runAlgorithm();});
    connect(algoInput_,&QLineEdit::returnPressed,this,[this]{runAlgorithm();});
    connect(algorithmInput_,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](int){
        const QString id=algorithmInput_->currentData().toString();
        if(id=="lcs")algoInput_->setPlaceholderText("AGGTAB|GXTXAYB");
        else if(id=="naive"||id=="rk"||id=="dfa"||id=="kmp")algoInput_->setPlaceholderText("bananana|ana  (text|pattern)");
        else if(id=="huffman")algoInput_->setPlaceholderText("Enter text to compress, e.g. BANANA BANDANA");
        else if(id=="power")algoInput_->setPlaceholderText("base, exponent, modulus  e.g. 2, 20, 1000000007");
        else if(id=="subset")algoInput_->setPlaceholderText("target|numbers  e.g. 9|3, 34, 4, 12, 5, 2");
        else if(id=="knapsack"||id.startsWith("bnb_"))algoInput_->setPlaceholderText("capacity|weights|values  e.g. 7|1,3,4,5|1,4,5,7");
        else if(id=="queens")algoInput_->setPlaceholderText("N (1..12), e.g. 8");
        else if(id=="binary_iter"||id=="binary_rec")algoInput_->setPlaceholderText("key|numbers  e.g. 7|5,3,9,1,7");
        else if(id=="mchain")algoInput_->setPlaceholderText("Matrix dimensions, e.g. 10, 20, 30, 40");
        else if(id=="crt")algoInput_->setPlaceholderText("residues|moduli  e.g. 2,3,2|3,5,7");
        else algoInput_->setPlaceholderText("Comma-separated numbers; empty uses built-in demo");
        algoHint_->setText("Custom input is optional. Graph and matrix algorithms run on a documented sample instance.");
    });
    algorithmInput_->setCurrentIndex(0);runAlgorithm();page->addStretch();return root;
}

QWidget* MainWindow::createBenchmark(){
    QVBoxLayout* page=nullptr;auto* root=scrollPage(page);
    auto* controls=card(row(11,17));auto* cl=qobject_cast<QHBoxLayout*>(controls->layout());
    cl->addWidget(label("BENCHMARK GROUP",9,true,MUTED));
    benchmarkInput_=new QComboBox();benchmarkInput_->addItems({"Sorting (Merge vs Quick)","Searching (Binary iterative vs recursive)","String matching (Naive vs KMP vs Rabin-Karp)"});
    cl->addWidget(benchmarkInput_);
    cl->addWidget(label("Data size",9,false,MUTED));
    benchmarkSize_=new QSpinBox();benchmarkSize_->setRange(20,25000);benchmarkSize_->setSingleStep(500);
    benchmarkSize_->setValue(2500);cl->addWidget(benchmarkSize_);
    auto* run=button("RUN BENCHMARK",true);cl->addWidget(run);page->addWidget(controls);
    connect(run,&QPushButton::clicked,this,[this]{runBenchmarks();});
    auto* chart=card(column(12,17));auto* chl=qobject_cast<QVBoxLayout*>(chart->layout());
    chl->addWidget(label("RUNTIME COMPARISON",11,true));
    chl->addWidget(label("Measured wall-clock milliseconds • smaller is better",9,false,MUTED));
    benchmarkChart_=new BarChart();benchmarkChart_->setMinimumHeight(215);chl->addWidget(benchmarkChart_);
    page->addWidget(chart);
    auto* rows=card(column(11,17));auto* rl=qobject_cast<QVBoxLayout*>(rows->layout());
    rl->addWidget(label("COMPLEXITY & VALIDATION",11,true));
    benchmarkTable_=tableWidget({"Algorithm","N","Time (ms)","Time complexity","Extra memory","Correct?"});
    benchmarkTable_->setMinimumHeight(220);rl->addWidget(benchmarkTable_);page->addWidget(rows);
    page->addWidget(label("Benchmark data is deterministic (seed = 42). Repetitions are included for small runtimes. Timings vary by machine and are not guaranteed to favor a specific algorithm on all input shapes.",9,false,MUTED));
    page->addStretch();return root;
}

QWidget* MainWindow::createReport(){
    QVBoxLayout* page=nullptr;auto* root=scrollPage(page);
    auto* intro=card(column(11,17));auto* il=qobject_cast<QVBoxLayout*>(intro->layout());
    il->addWidget(label("EVIDENCE-BASED ALGORITHM COMPARISON",11,true));
    il->addWidget(label("Runs 3 workload scenarios × 2 seating policies × 3 kitchen policies. All 18 combinations are simulated for 90 minutes on equivalent deterministic inputs.",10,false,MUTED));
    auto* controls=row(12);auto* simulate=button("GENERATE 18 SCENARIO RESULTS",true);
    controls->addWidget(simulate);auto* exportBtn=button("EXPORT REPORT CSV");controls->addWidget(exportBtn);
    controls->addStretch();il->addLayout(controls);page->addWidget(intro);
    auto* report=card(column(12,17));auto* rl=qobject_cast<QVBoxLayout*>(report->layout());
    rl->addWidget(label("STRATEGY COMPARISON",11,true));
    compareTable_=tableWidget({"Scenario","Seating","Kitchen","Served","Completed","Waiting","Mean wait","Utilization"});
    compareTable_->setMinimumHeight(375);rl->addWidget(compareTable_);
    reportNote_=label("Press Generate to compare strategies.",10,false,MUTED);
    rl->addWidget(reportNote_);page->addWidget(report);
    connect(simulate,&QPushButton::clicked,this,[this]{generateReport();});
    connect(exportBtn,&QPushButton::clicked,this,[this]{
        if(compareTable_->rowCount()==0){generateReport();}
        QString file=QFileDialog::getSaveFileName(this,"Export scenario report","restaurant_comparison.csv","CSV Files (*.csv)");
        if(file.isEmpty())return;QFile f(file);
        if(!f.open(QIODevice::WriteOnly|QIODevice::Text)){QMessageBox::warning(this,"Export failed",f.errorString());return;}
        QTextStream out(&f);out<<"Scenario,Seating,Kitchen,Served,Completed,Waiting,Mean wait,Utilization\n";
        for(int r=0;r<compareTable_->rowCount();++r){QStringList fields;
            for(int c=0;c<compareTable_->columnCount();++c)fields<<cleanCSV(compareTable_->item(r,c)->text());
            out<<fields.join(",")<<"\n";}
        appendLog("Scenario comparison exported.");
    });
    page->addStretch();return root;
}

QWidget* MainWindow::createGuide(){
    QVBoxLayout* page=nullptr;auto* root=scrollPage(page);
    auto* g=card(column(13,22));auto* v=qobject_cast<QVBoxLayout*>(g->layout());
    v->addWidget(label("PROJECT 49  /  DESIGN AND ANALYSIS OF ALGORITHMS",13,true,GREEN));
    v->addWidget(label("Restaurant Reservation, Table & Kitchen Workflow Optimizer",15,true));
    v->addWidget(label("A portable C++17 + Qt desktop simulation of booking, capacity allocation, food preparation and measurable algorithm trade-offs.",10,false,MUTED));
    const std::vector<std::pair<QString,QString>>items={
        {"01   DATA STRUCTURES","Structs for reservations, tables and kitchen tickets; vectors for collections; adjacency lists for routing; queues and heaps for scheduling."},
        {"02   SORTING + SEARCHING","Merge Sort, Quick Sort, iterative and recursive Binary Search. Benchmark from the Algorithm Lab."},
        {"03   DIVIDE & CONQUER","Maximum subarray, modular fast powering, celebrity elimination and 2x2 Strassen matrix multiplication."},
        {"04   GREEDY + GRAPH","Activity selection, interval partitioning, Huffman coding, Dijkstra shortest paths, Prim and Kruskal MST."},
        {"05   DYNAMIC PROGRAMMING","0/1 Knapsack, Matrix-Chain Multiplication, LCS, Optimal BST, Bellman-Ford, Floyd-Warshall, Held-Karp TSP."},
        {"06   BACKTRACKING + BRANCH & BOUND","N-Queens and subset sum; exact knapsack under FIFO, LIFO and best-bound node exploration."},
        {"07   FLOW + MATCHING","Ford-Fulkerson max flow and bipartite maximum matching. The actual table allocator uses matching with capacity constraints."},
        {"08   STRING / NUMBER THEORY","Naive, Rabin-Karp, finite automaton, KMP, Chinese Remainder Theorem and basic recurrence complexity mapping."},
        {"09   THREE LIVE SCENARIOS","Normal workload, peak-hour rush and capacity shortage. Compare FIFO/SJF/priority kitchen and Greedy/Matching seating."},
        {"10   TEST + EXPORT","Automated C++ test suite, benchmark correctness indicators, CSV reservation import/export, JSON session save/load and report export."}
    };
    for(const auto& pair:items){auto* section=column(5,0);section->addWidget(label(pair.first,11,true,BLUE));
        section->addWidget(label(pair.second,10,false,TEXT));v->addLayout(section);}
    page->addWidget(g);
    auto* demo=card(column(10,18));auto* dl=qobject_cast<QVBoxLayout*>(demo->layout());
    dl->addWidget(label("4-MINUTE LIVE DEMONSTRATION",12,true));
    dl->addWidget(label("1. Start with Normal Service on Overview and advance 20 minutes. Explain occupied tables, waiting guests and kitchen tickets.\n\n"
                        "2. Open Reservations: add a VIP group and show maximum bipartite matching versus first-fit greedy.\n\n"
                        "3. Open Floor & Routing: click any table; discuss how Dijkstra computes shortest kitchen-to-table delivery paths.\n\n"
                        "4. Open Kitchen Queue: switch FIFO, SJF, Priority and advance 10 minutes. Explain dispatch to 3 chefs.\n\n"
                        "5. Open Algorithm Lab: execute merge sort, KMP, knapsack and Ford-Fulkerson. Show source files.\n\n"
                        "6. Open Benchmarks & Scenario Report. Compare execution time, correctness, waiting times and utilization.",10,false,TEXT));
    page->addWidget(demo);page->addStretch();return root;
}

void MainWindow::runAlgorithm(){
    if(!algorithmInput_||!algorithmOutput_)return;
    const QString id=algorithmInput_->currentData().toString();
    const QString raw=algoInput_->text().trimmed();
    const QStringList parts=raw.split('|');
    auto numbers=[&](const QString& s,const std::vector<int>& fallback){
        auto n=daa::parseNumbers(s.toStdString());return n.empty()?fallback:n;};
    QString title=algorithmInput_->currentText().section("•",1).trimmed();
    QString detail,answer,timeCost,spaceCost,application,trace;
    try{
        if(id=="merge"||id=="quick"){
            auto v=numbers(raw,{38,27,43,3,9,82,10});auto before=v;
            daa::SortStats st;if(id=="merge")daa::mergeSort(v,&st);else daa::quickSort(v,&st);
            answer=QString("Input: %1\nSorted: %2\nComparisons: %3\nMoves / swaps: %4")
                   .arg(asQString(daa::join(before)),asQString(daa::join(v))).arg(st.comparisons).arg(st.swaps);
            timeCost=id=="merge"?"O(n log n) in all cases":"O(n log n) average; O(n²) worst";
            spaceCost=id=="merge"?"O(n) auxiliary":"O(log n) average stack; O(n) worst stack";
            detail=id=="merge"?"Divide array into halves, sort each recursively, merge sorted halves.":
                "Partition about a pivot and recursively sort each side.";
            application="Sort booking records by time, guests or expected completion.";
            if(before.size()<=16){
                std::vector<int> demo=before;
                QStringList frames;frames<<"Initial: "+asQString(daa::join(demo));
                if(id=="merge"){
                    for(size_t width=1;width<demo.size();width*=2){
                        for(size_t start=0;start<demo.size();start+=width*2){
                            size_t mid=std::min(start+width,demo.size()),stop=std::min(start+width*2,demo.size());
                            std::inplace_merge(demo.begin()+start,demo.begin()+mid,demo.begin()+stop);
                        }
                        frames<<QString("Merge width %1: ").arg((int)width)+asQString(daa::join(demo));
                    }
                }else{
                    std::function<void(int,int)> rec=[&](int l,int r){
                        if(l>=r)return;
                        int pivot=demo[l+(r-l)/2],i=l,j=r;
                        while(i<=j){while(i<=r&&demo[i]<pivot)++i;
                            while(j>=l&&demo[j]>pivot)--j;
                            if(i<=j)std::swap(demo[i++],demo[j--]);}
                        frames<<QString("Pivot %1: ").arg(pivot)+asQString(daa::join(demo));
                        if(l<j)rec(l,j);if(i<r)rec(i,r);
                    };
                    if(!demo.empty())rec(0,(int)demo.size()-1);
                }
                trace=frames.join("\n");
            }
        }else if(id=="binary_iter"||id=="binary_rec"){
            int key=7;auto v=numbers(raw.isEmpty()?QString():parts.last(),{9,1,7,3,5,11,4});
            if(parts.size()>1)key=parts[0].toInt();
            daa::mergeSort(v);int pos=id=="binary_iter"?daa::binarySearchIterative(v,key):daa::binarySearchRecursive(v,key);
            answer=QString("Sorted data: %1\nTarget: %2\nIndex (zero based): %3")
                       .arg(asQString(daa::join(v))).arg(key).arg(pos);
            timeCost="O(log n)";spaceCost=id=="binary_iter"?"O(1)":"O(log n) recursion stack";
            detail="Repeatedly halve a sorted search interval.";application="Quickly retrieve a reservation from an indexed sorted list.";
            int low=0,high=(int)v.size()-1;QStringList steps;
            while(low<=high){int mid=low+(high-low)/2;
                steps<<QString("Range [%1, %2] | midpoint %3 | value %4").arg(low).arg(high).arg(mid).arg(v[mid]);
                if(v[mid]==key)break; if(v[mid]<key)low=mid+1;else high=mid-1;}
            trace=steps.join("\n");
        }else if(id=="maxsub"){
            auto v=numbers(raw,{-2,1,-3,4,-1,2,1,-5,4});answer=QString("Daily profit changes: %1\nMaximum contiguous sum: %2")
                       .arg(asQString(daa::join(v))).arg(daa::maximumSubarray(v));
            timeCost="O(n log n)";spaceCost="O(log n)";
            detail="Divide and conquer: best subarray lies left, right or crosses the midpoint.";
            application="Find best continuous profitable service period.";
        }else if(id=="power"){
            auto v=numbers(raw,{2,20,1000000007});if(v.size()<2)throw std::invalid_argument("Provide base, exponent, optional modulus");
            long long mod=v.size()>2?v[2]:1000000007LL;
            answer=QString("%1 ^ %2 mod %3 = %4").arg(v[0]).arg(v[1]).arg(mod).arg(daa::fastPower(v[0],std::max(0,v[1]),mod));
            timeCost="O(log exponent)";spaceCost="O(1)";detail="Binary exponentiation squares the base at each step.";
            application="Efficient repeated calculations and hash-related modular arithmetic.";
        }else if(id=="celebrity"){
            std::vector<std::vector<int>> k={{0,1,1,1},{0,0,0,0},{0,1,0,1},{0,1,0,0}};
            answer=QString("Knows matrix:\n0 1 1 1\n0 0 0 0\n0 1 0 1\n0 1 0 0\nCelebrity index: %1")
                    .arg(daa::findCelebrity(k));
            timeCost="O(n)";spaceCost="O(1)";
            detail="Eliminate candidates one by one, then verify the survivor.";
            application="Discover universally referenced or recognized entity in relation graph.";
        }else if(id=="strassen"){
            auto m=daa::strassen2x2({{1,2},{3,4}},{{5,6},{7,8}});
            answer=QString("A = [[1,2],[3,4]]\nB = [[5,6],[7,8]]\nA × B = [[%1,%2],[%3,%4]]")
                .arg(m[0][0]).arg(m[0][1]).arg(m[1][0]).arg(m[1][1]);
            timeCost="Generalized O(n^log₂7), about O(n^2.807)";spaceCost="O(n²) for full implementation";
            detail="Seven products replace eight in one 2×2 multiplication step. This project demonstrates the base block.";
            application="Matrix-based workload transforms.";
        }else if(id=="activity"||id=="interval"){
            std::vector<daa::Interval> ints={{1,4},{3,5},{0,6},{5,7},{8,9},{5,9}};
            if(!raw.isEmpty()){
                auto v=numbers(raw,{});if(v.size()%2)throw std::invalid_argument("Provide start,end pairs");
                ints.clear();for(size_t i=0;i<v.size();i+=2)ints.push_back({v[i],v[i+1]});}
            if(id=="activity"){
                auto selected=daa::activitySelection(ints);for(int& idx:selected)++idx;
                answer=QString("%1 intervals entered.\nChosen compatible activity indices (1-based): %2")
                    .arg((int)ints.size()).arg(asQString(daa::join(selected)));
                timeCost="O(n log n)";detail="Sort by finishing times, greedily select non-overlapping bookings.";
                application="Maximize non-conflicting reservation slots on one table.";
            }else{
                answer=QString("%1 intervals entered.\nMinimum simultaneous resources needed: %2")
                    .arg((int)ints.size()).arg(daa::intervalPartitioning(ints));
                timeCost="O(n log n)";detail="Process interval starts and release resources using a min-heap of end times.";
                application="Minimum chefs / tables needed under overlapping jobs.";
            }
            spaceCost="O(n)";
        }else if(id=="huffman"){
            const QString txt=raw.isEmpty()?"BANANA BANDANA":raw;auto codes=daa::huffmanCodes(txt.toStdString());
            int bits=0;QStringList out;for(auto [c,code]:codes){out<<QString("'%1' → %2").arg(QChar(c)).arg(asQString(code));
                bits+=txt.count(QChar(c))*(int)code.size();}
            answer=QString("Input: %1\nHuffman prefix codes:\n%2\nEncoded bits: %3 vs %4 naive (8-bit)")
                .arg(txt,out.join("\n")).arg(bits).arg((int)txt.size()*8);
            timeCost="O(n + k log k), k = distinct symbols";spaceCost="O(k)";
            detail="Build prefix tree by repeatedly combining two lowest-frequency nodes.";
            application="Compress repeated order/event labels for logs.";
        }else if(id=="dijkstra"||id=="prim"||id=="kruskal"){
            std::vector<std::vector<std::pair<int,int>>> g(5);
            std::vector<std::tuple<int,int,int>>edges={{4,0,1},{1,0,2},{2,1,2},{5,1,3},{8,2,3},{10,2,4},{2,3,4}};
            for(auto [w,u,v]:edges){g[u].push_back({v,w});g[v].push_back({u,w});}
            if(id=="dijkstra"){
                auto d=daa::dijkstra(g,0);answer="Graph: 5 service nodes. Distances from kitchen node 0:\n"+asQString(daa::join(d));
                timeCost="O((V+E) log V) with binary heap";spaceCost="O(V+E)";
                detail="Extract closest unsettled node; relax adjacent nonnegative edges.";
                application="Kitchen-to-table delivery routing, implemented in the floor map.";
            }else{
                int result=id=="prim"?daa::primMST(g):daa::kruskalMST(5,edges);
                answer=QString("Weighted service network: 5 vertices, 7 edges.\nMST total infrastructure cost: %1").arg(result);
                timeCost=id=="prim"?"O(E log V)":"O(E log E)";spaceCost="O(V+E)";
                detail=id=="prim"?"Expand the cheapest edge from current spanning tree.":
                       "Sort edges by weight and accept those that join different DSU components.";
                application="Design low-cost service connections between sections of a restaurant.";
            }
        }else if(id=="knapsack"||id.startsWith("bnb_")){
            int cap=7;std::vector<int>w={1,3,4,5},v={1,4,5,7};
            if(parts.size()==3){cap=parts[0].toInt();w=numbers(parts[1],{});v=numbers(parts[2],{});}
            else if(!raw.isEmpty())throw std::invalid_argument("Expected capacity|weights|values");
            int best=0;
            if(id=="knapsack")best=daa::knapsack01(w,v,cap);
            else {auto mode=id=="bnb_fifo"?daa::BoundPolicy::FIFO:id=="bnb_lifo"?daa::BoundPolicy::LIFO:daa::BoundPolicy::BestBound;
                best=daa::branchAndBoundKnapsack(w,v,cap,mode);}
            answer=QString("Capacity: %1\nWeights: %2\nValues: %3\nExact maximum value: %4")
                .arg(cap).arg(asQString(daa::join(w)),asQString(daa::join(v))).arg(best);
            timeCost=id=="knapsack"?"O(items × capacity) pseudo-polynomial":"O(2^n) worst case; bounds prune nodes";
            spaceCost=id=="knapsack"?"O(capacity)":"O(2^n) worst-case pending nodes";
            detail=id=="knapsack"?"DP computes maximum obtainable value at each capacity.":
               "Branch on selecting/skipping each item; prune nodes whose fractional upper bound cannot beat the incumbent.";
            application="Select menu batches under kitchen resource limits.";
        }else if(id=="mchain"){
            auto dim=numbers(raw,{10,30,5,60});
            answer=QString("Dimension chain: %1\nMinimum scalar multiplications: %2")
                .arg(asQString(daa::join(dim))).arg(daa::matrixChainOrder(dim));
            timeCost="O(n³)";spaceCost="O(n²)";
            detail="Dynamic programming tests each possible split point in a product chain.";
            application="Choose best order to evaluate matrices in analytics.";
        }else if(id=="lcs"){
            QString a=parts.size()>=2?parts[0]:"AGGTAB",b=parts.size()>=2?parts[1]:"GXTXAYB";
            answer=QString("First sequence: %1\nSecond sequence: %2\nLCS length: %3")
                .arg(a,b).arg(daa::longestCommonSubsequence(a.toStdString(),b.toStdString()));
            timeCost="O(nm)";spaceCost="O(min(n,m)) with smaller dimension as second string";
            detail="DP identifies the longest sequence preserving order in both inputs.";
            application="Compare changing reservation/event histories.";
        }else if(id=="obst"){
            auto p=numbers(raw,{});std::vector<double>probs={0.15,0.1,0.05,0.1,0.2};
            if(!p.empty()){probs.clear();for(int x:p)probs.push_back(x/100.0);}
            answer=QString("Successful key probabilities: %1 keys\nMinimum weighted search cost: %2")
                  .arg((int)probs.size()).arg(daa::optimalBST(probs),0,'f',3);
            timeCost="O(n³)";spaceCost="O(n²)";
            detail="Test each possible root to minimize weighted successful-search comparisons (no unsuccessful key weights).";
            application="Optimize search tree shape for common menu lookup keys.";
        }else if(id=="bellman"){
            std::vector<std::tuple<int,int,int>>e={{0,1,6},{0,2,7},{1,3,5},{1,4,-4},{2,3,-3},{3,1,-2},{4,3,7}};
            auto d=daa::bellmanFord(5,e,0);
            QStringList out;for(auto x:d)out<<QString::number(x);
            answer="Source: 0\nDirected edges allow negative weights.\nShortest distances: "+out.join(", ");
            timeCost="O(VE)";spaceCost="O(V)";
            detail="Relax all edges V-1 times; detect reachable negative cycles.";
            application="Route with discounts or negative adjustments (Dijkstra cannot do that).";
        }else if(id=="floyd"){
            const int I=100000000;auto d=daa::floydWarshall({{0,3,I,7},{8,0,2,I},{5,I,0,1},{2,I,I,0}});
            QStringList lines;for(auto& row:d)lines<<asQString(daa::join(row));
            answer="All-pairs shortest distance matrix:\n"+lines.join("\n");
            timeCost="O(V³)";spaceCost="O(V²)";
            detail="Use each node k as intermediate in every candidate path (i,j).";
            application="Precompute all table-to-table delivery distances.";
        }else if(id=="tsp"){
            int tour=daa::tspHeldKarp({{0,10,15,20},{10,0,35,25},{15,35,0,30},{20,25,30,0}});
            answer=QString("Delivery stops: 4 (including start/end).\nShortest exact round trip: %1 units").arg(tour);
            timeCost="O(n² × 2^n)";spaceCost="O(n × 2^n)";
            detail="Held-Karp subset dynamic programming; sample limited to 11 stops for memory safety.";
            application="Exact optimal route for a small number of food delivery stops.";
        }else if(id=="queens"){
            int n=raw.isEmpty()?8:raw.toInt();
            answer=QString("Board size: %1 × %1\nValid non-attacking placements: %2").arg(n).arg(daa::nQueens(n));
            timeCost="O(n!) search upper bound";spaceCost="O(n) recursion (bitmask state)";
            detail="Place one queen per row and backtrack whenever a column or diagonal conflicts.";
            application="Demonstrates exact combinatorial feasibility checking.";
        }else if(id=="subset"){
            int target=9;std::vector<int>v={3,34,4,12,5,2};
            if(parts.size()==2){target=parts[0].toInt();v=numbers(parts[1],{});}
            else if(!raw.isEmpty())throw std::invalid_argument("Expected target|numbers");
            answer=QString("Values: %1\nTarget: %2\nFeasible: %3")
                .arg(asQString(daa::join(v))).arg(target).arg(daa::subsetSum(v,target)?"YES":"NO");
            timeCost="O(2^n) worst case";spaceCost="O(n) recursion and suffix bounds";
            detail="Include/exclude each candidate; prune when remaining positives cannot reach target.";
            application="Check whether exact kitchen preparation budget is achievable.";
        }else if(id=="flow"){
            int flow=daa::fordFulkerson({{0,16,13,0,0,0},{0,0,10,12,0,0},
                {0,4,0,0,14,0},{0,0,9,0,0,20},{0,0,0,7,0,4},{0,0,0,0,0,0}},0,5);
            answer=QString("6-node flow network with source 0 and sink 5.\nMaximum feasible flow: %1").arg(flow);
            timeCost="O(V E²) for Edmonds-Karp BFS augmentations";spaceCost="O(V²) capacity matrix";
            detail="Repeatedly find augmenting paths in residual graph and update flow.";
            application="Compute upper throughput from kitchen stations to service channels.";
        }else if(id=="match"){
            std::vector<std::vector<int>>g={{0,1},{0},{1,2},{2}};
            auto m=daa::bipartiteMatch(g,3);int matched=0;QStringList result;
            for(size_t i=0;i<m.size();++i){if(m[i]>=0)++matched;
                result<<QString("Guest group %1 -> table slot %2").arg(i).arg(m[i]>=0?QString::number(m[i]):"UNASSIGNED");}
            answer=QString("Four groups vs three available tables.\nMax matched: %1\n%2")
                .arg(matched).arg(result.join("\n"));
            timeCost="O(VE) augmenting-path DFS";spaceCost="O(V+E)";
            detail="Try each group's feasible tables; reassign existing group by augmenting path if needed.";
            application="Core optimized seating engine enforces party size / table capacity.";
        }else if(id=="crt"){
            std::vector<int>r={2,3,2},m={3,5,7};
            if(parts.size()==2){r=numbers(parts[0],{});m=numbers(parts[1],{});}
            else if(!raw.isEmpty())throw std::invalid_argument("Expected residues|moduli");
            answer=QString("Residues: %1\nModuli: %2\nSmallest nonnegative solution: %3")
                .arg(asQString(daa::join(r)),asQString(daa::join(m))).arg(daa::chineseRemainder(r,m));
            timeCost="O(k log M) with extended Euclid per modulus";spaceCost="O(k) input";
            detail="Combine congruences incrementally using modular inverses; requires pairwise coprime moduli.";
            application="Synchronize periodic service cycles with coprime periods.";
        }else if(id=="naive"||id=="rk"||id=="dfa"||id=="kmp"){
            QString text=parts.size()>=2?parts[0]:"bananana",pat=parts.size()>=2?parts[1]:"ana";
            if(pat.isEmpty())throw std::invalid_argument("Pattern must be nonempty");
            std::vector<int>occ;
            if(id=="naive")occ=daa::naiveSearch(text.toStdString(),pat.toStdString());
            if(id=="rk")occ=daa::rabinKarp(text.toStdString(),pat.toStdString());
            if(id=="dfa")occ=daa::finiteAutomatonSearch(text.toStdString(),pat.toStdString());
            if(id=="kmp")occ=daa::kmpSearch(text.toStdString(),pat.toStdString());
            answer=QString("Text: %1\nPattern: %2\nMatches at zero-based indices: %3\nTotal: %4")
                .arg(text,pat,asQString(daa::join(occ))).arg((int)occ.size());
            timeCost=id=="naive"?"O(nm) worst case":id=="rk"?"O(n+m) expected; O(nm) hash collision worst":
                     id=="dfa"?"O(256m² + n) for shown simple DFA build":"O(n+m)";
            spaceCost=id=="dfa"?"O(256m)":id=="naive"?"O(1)": "O(m)";
            detail=id=="naive"?"Compare the pattern against each possible starting position.":
                   id=="rk"?"Use rolling hashes; confirm hash matches character-by-character.":
                   id=="dfa"?"Pre-build a deterministic finite automaton of prefix states.":
                   "Compute the LPS failure function; reuse matched prefixes on mismatch.";
            application="Search dish names, reservation notes and event logs.";
            if(id=="kmp"){
                std::vector<int>lps(pat.size(),0);int j=0;
                for(int i=1;i<pat.size();){
                    if(pat[i]==pat[j])lps[i++]=++j;
                    else if(j)j=lps[j-1];else lps[i++]=0;
                }
                trace="KMP LPS table: "+asQString(daa::join(lps))+
                      "\nOn a mismatch after j matched characters, use j = LPS[j-1] instead of restarting.";
            }
        }else if(id=="master"){
            answer="T(n) = 2T(n/2) + n  =>  Θ(n log n)  [Merge Sort]\n"
                   "T(n) = T(n/2) + 1  =>  Θ(log n)  [Binary Search]\n"
                   "T(n) = 7T(n/2) + n² => Θ(n^log₂7) [Strassen]\n"
                   "T(n) = T(n-1) + n => Θ(n²) [Simple nested recurrence]";
            timeCost="Depends on recurrence";spaceCost="Depends on implementation";
            detail="Master theorem: compare f(n) with n^(log_b a); verify assumptions before applying.";
            application="Justify theoretical runtime before practical benchmarking.";
        }else throw std::invalid_argument("Unknown algorithm");
        QString result="<div style='font-family:Segoe UI;color:#e8f4ff'>"
            "<h2 style='color:#49e8ba;margin-bottom:5px'>"+title.toHtmlEscaped()+"</h2>"
            "<p style='color:#9bb5ca'>"+detail.toHtmlEscaped()+"</p>"
            "<h3 style='color:#75b9ff'>Executed result</h3>"
            "<pre style='font-family:Consolas,monospace;white-space:pre-wrap;color:#f7e0b0'>"+answer.toHtmlEscaped()+"</pre>" +
            (trace.isEmpty()?QString():"<h3 style='color:#75b9ff'>Step-by-step trace</h3><pre style='font-family:Consolas,monospace;white-space:pre-wrap;color:#c7dbf1'>"+trace.toHtmlEscaped()+"</pre>")+ 
            "<p><b style='color:#4fdbb8'>Time:</b> "+timeCost.toHtmlEscaped()+"</p>"
            "<p><b style='color:#4fdbb8'>Extra space:</b> "+spaceCost.toHtmlEscaped()+"</p>"
            "<p><b style='color:#4fdbb8'>Restaurant application:</b> "+application.toHtmlEscaped()+"</p></div>";
        algorithmOutput_->setHtml(result);
        algoHint_->setText("C++ source: src/algorithms.cpp   •   Module executed successfully");
    }catch(const std::exception& e){
        algorithmOutput_->setHtml("<h3 style='color:#ff858e'>Input error</h3><p>"+QString(e.what()).toHtmlEscaped()+"</p>");
    }
}

void MainWindow::runBenchmarks(){
    if(!benchmarkTable_)return;
    struct Result {QString name,complexity,memory;double ms;bool correct;};
    QVector<Result> results;
    const int n=benchmarkSize_->value();
    const int choice=benchmarkInput_->currentIndex();
    volatile long long useResult=0;
    auto record=[&](const QString& name,const QString& time,const QString& memory,
                    const std::function<bool()>& process){
        QElapsedTimer timer;timer.start();bool correct=process();
        double millis=timer.nsecsElapsed()/1000000.0;
        results.push_back({name,time,memory,millis,correct});
    };
    if(choice==0){
        std::mt19937 gen(42);std::uniform_int_distribution<int>dist(-10000,10000);
        std::vector<int>data(n);for(int& x:data)x=dist(gen);
        auto expected=data;std::sort(expected.begin(),expected.end());
        record("Merge Sort","O(n log n)","O(n)",[&]{auto a=data;daa::mergeSort(a);useResult+=a[n/2];return a==expected;});
        record("Quick Sort","O(n log n) avg","O(log n) avg",[&]{auto a=data;daa::quickSort(a);useResult+=a[n/2];return a==expected;});
    }else if(choice==1){
        std::vector<int>data(n);std::iota(data.begin(),data.end(),0);
        constexpr int repetitions=100000;const int target=n/2;
        record("Binary Search - Iterative","O(log n)","O(1)",[&]{
            bool okay=true;for(int k=0;k<repetitions;++k){int idx=daa::binarySearchIterative(data,target);
                if(idx!=target)okay=false;useResult+=idx%3;}return okay;});
        record("Binary Search - Recursive","O(log n)","O(log n)",[&]{
            bool okay=true;for(int k=0;k<repetitions;++k){int idx=daa::binarySearchRecursive(data,target);
                if(idx!=target)okay=false;useResult+=idx%3;}return okay;});
    }else{
        // Repeated text is an intentionally hard overlapping-match case for naive search.
        std::string data(n,'a');for(int i=97;i<n;i+=101)data[i]='b';
        const std::string pat="aaaaaab";auto expected=daa::naiveSearch(data,pat);
        record("Naive Matching","O(nm)","O(1)",[&]{auto r=daa::naiveSearch(data,pat);useResult+=r.size();return r==expected;});
        record("KMP","O(n+m)","O(m)",[&]{auto r=daa::kmpSearch(data,pat);useResult+=r.size();return r==expected;});
        record("Rabin-Karp","O(n+m) expected","O(1)",[&]{auto r=daa::rabinKarp(data,pat);useResult+=r.size();return r==expected;});
    }
    Q_UNUSED(useResult);
    benchmarkTable_->setRowCount(results.size());QVector<QPair<QString,double>>bars;
    for(int i=0;i<results.size();++i){const auto& x=results[i];
        setCell(benchmarkTable_,i,0,x.name);setCell(benchmarkTable_,i,1,QString::number(n));
        setCell(benchmarkTable_,i,2,QString::number(x.ms,'f',4));setCell(benchmarkTable_,i,3,x.complexity);
        setCell(benchmarkTable_,i,4,x.memory);setCell(benchmarkTable_,i,5,x.correct?"PASS":"FAIL",x.correct?GREEN:RED);
        bars.push_back({x.name,x.ms});
    }
    benchmarkChart_->setBars(bars," ms");
    appendLog(QString("Benchmark completed: %1 values (%2 algorithms).").arg(n).arg(results.size()));
}

void MainWindow::generateReport(){
    if(!compareTable_)return;
    auto report=engine_.compare(90);compareTable_->setRowCount((int)report.size());
    double normalWait=0,rushWait=0,shortWait=0;int kNormal=0,kRush=0,kShort=0;
    for(int i=0;i<(int)report.size();++i){auto& r=report[i];
        setCell(compareTable_,i,0,asQString(restaurant::Engine::scenarioName(r.scenario)));
        setCell(compareTable_,i,1,seatName(r.seating));setCell(compareTable_,i,2,policyName(r.kitchen));
        setCell(compareTable_,i,3,QString::number(r.served),GREEN);
        setCell(compareTable_,i,4,QString::number(r.completed));
        setCell(compareTable_,i,5,QString::number(r.waiting),r.waiting>0?AMBER:MUTED);
        setCell(compareTable_,i,6,QString::number(r.averageWait,'f',1)+" min");
        setCell(compareTable_,i,7,QString::number(r.utilization,'f',1)+"%");
        if(r.scenario==restaurant::Scenario::Normal){normalWait+=r.averageWait;++kNormal;}
        else if(r.scenario==restaurant::Scenario::Rush){rushWait+=r.averageWait;++kRush;}
        else{shortWait+=r.averageWait;++kShort;}
    }
    normalWait/=std::max(1,kNormal);rushWait/=std::max(1,kRush);shortWait/=std::max(1,kShort);
    reportNote_->setText(QString("Average waiting time (across all strategies): Normal %1 min  |  Rush %2 min  |  Shortage %3 min. "
        "These figures are simulated measurements, not guaranteed improvements; compare individual rows for trade-offs.")
        .arg(normalWait,0,'f',1).arg(rushWait,0,'f',1).arg(shortWait,0,'f',1));
    appendLog("18 reproducible strategy/scenario combinations evaluated.");
}

void MainWindow::refresh(){
    if(!clock_)return;
    clock_->setText(qtime(engine_.minute()));
    scenarioTag_->setText(asQString(engine_.scenarioName()).toUpper());
    if(scenarioInput_){QSignalBlocker block(scenarioInput_);scenarioInput_->setCurrentIndex((int)engine_.scenario());}
    if(seatPolicy_){QSignalBlocker block(seatPolicy_);seatPolicy_->setCurrentIndex((int)engine_.seatPolicy());}
    if(kitchenPolicy_){QSignalBlocker block(kitchenPolicy_);kitchenPolicy_->setCurrentIndex((int)engine_.kitchenPolicy());}
    refreshDashboard();refreshReservations();refreshKitchen();refreshFloor();
}
void MainWindow::refreshDashboard(){
    auto m=engine_.metrics();
    if(!metricReservations_)return;
    metricReservations_->setText(QString("%1 / %2").arg(m.seated).arg((int)engine_.reservations().size()));
    metricTables_->setText(QString::number(m.utilization,'f',0)+"%");
    metricWait_->setText(QString::number(m.averageWait,'f',1)+" min");
    metricOrders_->setText(QString("%1 tickets").arg(m.queue+m.cooking));
    dashboardChart_->setBars({{"Waiting guests",(double)m.waiting},
        {"Tables occupied",(double)m.activeTables},
        {"Kitchen queued",(double)m.queue},
        {"Kitchen cooking",(double)m.cooking},
        {"Orders served",(double)m.served}});
    const QString insight=QString("<b>Availability:</b> %1/%2 tables occupied (%3/%4 seats).<br><br>"
        "<b>Throughput:</b> %5 orders delivered, %6 parties completed.<br><br>"
        "<b>Pressure:</b> %7 groups currently waiting; %8 kitchen tickets queued.<br><br>"
        "<b>Estimated served-order revenue:</b> ₹%9")
            .arg(m.activeTables).arg(m.usableTables).arg(m.occupiedSeats).arg(m.totalSeats)
            .arg(m.served).arg(m.completed).arg(m.waiting).arg(m.queue).arg(m.revenue);
    summaryText_->setText(insight);
}
void MainWindow::refreshReservations(){
    if(!resTable_)return;
    const auto& records=engine_.reservations();
    int selected=-1;if(auto* itm=resTable_->item(resTable_->currentRow(),0))selected=itm->text().mid(1).toInt();
    resTable_->setRowCount((int)records.size());
    for(int i=0;i<(int)records.size();++i){const auto& r=records[i];
        setCell(resTable_,i,0,"R"+QString::number(r.id));
        setCell(resTable_,i,1,asQString(r.guest));setCell(resTable_,i,2,QString::number(r.guests));
        setCell(resTable_,i,3,qtime(r.bookedMinute));setCell(resTable_,i,4,QString::number(r.duration)+" min");
        setCell(resTable_,i,5,r.vip?"VIP":"Normal",r.vip?AMBER:MUTED);
        setCell(resTable_,i,6,asQString(r.status),stateColor(asQString(r.status)));
        setCell(resTable_,i,7,r.tableId>=0?"T"+QString::number(r.tableId):"-");
        int wait=r.seatedMinute>=0?r.seatedMinute-r.bookedMinute:
            (r.status=="Waiting"&&engine_.minute()>=r.bookedMinute?engine_.minute()-r.bookedMinute:-1);
        setCell(resTable_,i,8,wait>=0?QString::number(wait)+" min":"-");
        if(r.id==selected)resTable_->selectRow(i);
    }
}
void MainWindow::refreshKitchen(){
    if(!ordersTable_)return;
    const auto& records=engine_.orders();ordersTable_->setRowCount((int)records.size());
    for(int i=0;i<(int)records.size();++i){const auto& o=records[i];
        setCell(ordersTable_,i,0,"K"+QString::number(o.id));
        setCell(ordersTable_,i,1,"T"+QString::number(o.tableId));
        setCell(ordersTable_,i,2,asQString(o.dish));setCell(ordersTable_,i,3,QString::number(o.priority),o.priority>1?AMBER:MUTED);
        setCell(ordersTable_,i,4,QString::number(o.prepTotal));setCell(ordersTable_,i,5,QString::number(o.remaining));
        setCell(ordersTable_,i,6,asQString(o.status),stateColor(asQString(o.status)));
        setCell(ordersTable_,i,7,o.chefId>=0?"Chef "+QString::number(o.chefId):"-");
    }
    int previously=orderReservation_->currentData().toInt();
    QSignalBlocker block(orderReservation_);orderReservation_->clear();
    for(const auto& r:engine_.reservations())if(r.status=="Seated")
        orderReservation_->addItem(QString("T%1 • %2").arg(r.tableId).arg(asQString(r.guest)),r.id);
    for(int i=0;i<orderReservation_->count();++i)if(orderReservation_->itemData(i).toInt()==previously){
        orderReservation_->setCurrentIndex(i);break;}
}
void MainWindow::refreshFloor(){
    if(!floor_||!routeInput_)return;
    int target=routeInput_->currentData().toInt();floor_->setTables(engine_.tables(),target);
    if(target<1)return;
    auto path=engine_.pathToTable(target);QStringList nodes;
    for(int node:path){if(node==0)nodes<<"Kitchen";else if(node==1)nodes<<"Central aisle";
        else if(node==2)nodes<<"West aisle";else if(node==3)nodes<<"East aisle";
        else nodes<<QString("Table %1").arg(node-3);}
    const auto& t=engine_.tables()[target-1];
    routeInfo_->setText(QString("<b style='color:#3be0b8'>Dijkstra route:</b> %1"
        "<br><br><b>Distance:</b> %2 weighted units. <b>Capacity:</b> %3 seats. <b>Availability:</b> %4.")
        .arg(nodes.join(" → ")).arg(engine_.pathDistance(target)).arg(t.seats)
        .arg(t.outOfService?"Out of service":t.reservationId>=0?"Occupied":"Available"));
}

void MainWindow::saveSession(){
    QString file=QFileDialog::getSaveFileName(this,"Save restaurant session","restaurant_session.json","JSON Files (*.json)");
    if(file.isEmpty())return;
    QJsonObject root;
    root["format"]="RestaurantFlow-1";root["minute"]=engine_.minute();
    root["scenario"]=(int)engine_.scenario();root["seatPolicy"]=(int)engine_.seatPolicy();
    root["kitchenPolicy"]=(int)engine_.kitchenPolicy();
    QJsonArray tables,reservations,orders;
    for(const auto& t:engine_.tables()){
        QJsonObject obj;obj["id"]=t.id;obj["seats"]=t.seats;obj["x"]=t.x;obj["y"]=t.y;
        obj["reservationId"]=t.reservationId;obj["outOfService"]=t.outOfService;tables.append(obj);
    }
    for(const auto& r:engine_.reservations()){
        QJsonObject obj;obj["id"]=r.id;obj["guest"]=asQString(r.guest);obj["guests"]=r.guests;
        obj["bookedMinute"]=r.bookedMinute;obj["duration"]=r.duration;obj["vip"]=r.vip;
        obj["status"]=asQString(r.status);obj["tableId"]=r.tableId;obj["seatedMinute"]=r.seatedMinute;
        reservations.append(obj);
    }
    for(const auto& o:engine_.orders()){
        QJsonObject obj;obj["id"]=o.id;obj["reservationId"]=o.reservationId;
        obj["tableId"]=o.tableId;obj["dish"]=asQString(o.dish);
        obj["prepTotal"]=o.prepTotal;obj["remaining"]=o.remaining;obj["priority"]=o.priority;
        obj["createdMinute"]=o.createdMinute;obj["readyMinute"]=o.readyMinute;
        obj["chefId"]=o.chefId;obj["status"]=asQString(o.status);orders.append(obj);
    }
    root["tables"]=tables;root["reservations"]=reservations;root["orders"]=orders;
    QFile out(file);if(!out.open(QIODevice::WriteOnly|QIODevice::Truncate)){
        QMessageBox::warning(this,"Cannot save",out.errorString());return;}
    out.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    appendLog("Session saved to JSON.");
}
void MainWindow::loadSession(){
    QString file=QFileDialog::getOpenFileName(this,"Load restaurant session",QString(),"JSON Files (*.json)");
    if(file.isEmpty())return;QFile input(file);
    if(!input.open(QIODevice::ReadOnly)){QMessageBox::warning(this,"Cannot load",input.errorString());return;}
    QJsonParseError err;auto doc=QJsonDocument::fromJson(input.readAll(),&err);
    if(err.error!=QJsonParseError::NoError||!doc.isObject()){
        QMessageBox::warning(this,"Malformed JSON","Invalid JSON document.");return;}
    auto root=doc.object();if(root.value("format").toString()!="RestaurantFlow-1"){
        QMessageBox::warning(this,"Unsupported session","Not a RestaurantFlow v1 session.");return;}
    std::vector<restaurant::Table> tables;std::vector<restaurant::Reservation> reservations;
    std::vector<restaurant::Order> orders;
    for(const auto& value:root.value("tables").toArray()){
        auto v=value.toObject();restaurant::Table t;t.id=v.value("id").toInt();t.seats=v.value("seats").toInt();
        t.x=v.value("x").toInt();t.y=v.value("y").toInt();
        t.reservationId=v.value("reservationId").toInt(-1);t.outOfService=v.value("outOfService").toBool();
        tables.push_back(t);
    }
    for(const auto& value:root.value("reservations").toArray()){
        auto v=value.toObject();restaurant::Reservation r;r.id=v.value("id").toInt();
        r.guest=v.value("guest").toString().toStdString();r.guests=v.value("guests").toInt();
        r.bookedMinute=v.value("bookedMinute").toInt();r.duration=v.value("duration").toInt(30);
        r.vip=v.value("vip").toBool();r.status=v.value("status").toString().toStdString();
        r.tableId=v.value("tableId").toInt(-1);r.seatedMinute=v.value("seatedMinute").toInt(-1);
        reservations.push_back(r);
    }
    for(const auto& value:root.value("orders").toArray()){
        auto v=value.toObject();restaurant::Order o;o.id=v.value("id").toInt();
        o.reservationId=v.value("reservationId").toInt();o.tableId=v.value("tableId").toInt();
        o.dish=v.value("dish").toString().toStdString();o.prepTotal=v.value("prepTotal").toInt();
        o.remaining=v.value("remaining").toInt();o.priority=v.value("priority").toInt(1);
        o.createdMinute=v.value("createdMinute").toInt();o.readyMinute=v.value("readyMinute").toInt(-1);
        o.chefId=v.value("chefId").toInt(-1);o.status=v.value("status").toString().toStdString();
        orders.push_back(o);
    }
    try{
        if(tables.empty()||tables.size()!=12)throw std::invalid_argument("Expected 12 table records");
        engine_.restore(root.value("minute").toInt(),
             static_cast<restaurant::Scenario>(std::clamp(root.value("scenario").toInt(),0,2)),
             static_cast<restaurant::KitchenPolicy>(std::clamp(root.value("kitchenPolicy").toInt(),0,2)),
             static_cast<restaurant::SeatPolicy>(std::clamp(root.value("seatPolicy").toInt(),0,1)),
             tables,reservations,orders);
        timer_->stop();runButton_->setText("START");appendLog("Session restored from JSON.");refresh();
    }catch(const std::exception& e){QMessageBox::warning(this,"Invalid session",e.what());}
}
void MainWindow::exportCSV(){
    QString file=QFileDialog::getSaveFileName(this,"Export reservations","reservations.csv","CSV Files (*.csv)");
    if(file.isEmpty())return;QFile out(file);
    if(!out.open(QIODevice::WriteOnly|QIODevice::Text)){QMessageBox::warning(this,"Export failed",out.errorString());return;}
    QTextStream stream(&out);stream<<"id,guest,guests,arrival_minute,duration,vip,status,table\n";
    for(const auto& r:engine_.reservations()){
        stream<<r.id<<","<<cleanCSV(asQString(r.guest))<<","<<r.guests<<","<<r.bookedMinute
            <<","<<r.duration<<","<<(r.vip?"1":"0")<<","<<cleanCSV(asQString(r.status))<<","<<r.tableId<<"\n";
    }
    appendLog("Reservations exported as CSV.");
}
void MainWindow::importCSV(){
    QString file=QFileDialog::getOpenFileName(this,"Import reservation CSV",QString(),"CSV Files (*.csv)");
    if(file.isEmpty())return;QFile input(file);
    if(!input.open(QIODevice::ReadOnly|QIODevice::Text)){QMessageBox::warning(this,"Import failed",input.errorString());return;}
    struct Data{QString name;int guests,arrival,duration;bool vip;};
    std::vector<Data>data;QTextStream in(&input);int lineNo=0,invalid=0;
    while(!in.atEnd()){
        QString line=in.readLine().trimmed();++lineNo;if(line.isEmpty())continue;
        if(lineNo==1&&line.contains("guest",Qt::CaseInsensitive))continue;
        // Accept either export schema (id first) or import schema (guest first).
        bool exported=csvField(line,0).toInt()>0 && !csvField(line,1).isEmpty();
        int nameCol=exported?1:0,guestsCol=exported?2:1,arrivalCol=exported?3:2,
            durationCol=exported?4:3,vipCol=exported?5:4;
        bool ok1=false,ok2=false,ok3=false;
        int party=csvField(line,guestsCol).toInt(&ok1);
        int arrival=csvField(line,arrivalCol).toInt(&ok2);
        int duration=csvField(line,durationCol).toInt(&ok3);
        QString name=csvField(line,nameCol);
        QString vip=csvField(line,vipCol).toLower();
        if(name.isEmpty()||!ok1||!ok2||!ok3||party<1||party>16||arrival<0||duration<1){++invalid;continue;}
        data.push_back({name,party,arrival,duration,vip=="1"||vip=="true"||vip=="yes"});
    }
    if(data.empty()){QMessageBox::warning(this,"Empty import","No valid entries found. Expected guest,guests,arrival_minute,duration,vip");return;}
    timer_->stop();runButton_->setText("START");engine_.clearReservations();
    for(const auto& r:data)engine_.addReservation(r.name.toStdString(),r.guests,r.arrival,r.duration,r.vip);
    engine_.allocateTables();appendLog(QString("Imported %1 bookings from CSV (%2 skipped).").arg((int)data.size()).arg(invalid));
    refresh();QMessageBox::information(this,"Import complete",QString("Loaded %1 bookings. %2 invalid rows skipped.").arg((int)data.size()).arg(invalid));
}
