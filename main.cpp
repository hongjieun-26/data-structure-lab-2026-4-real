#include "MainWindow.h"
#include <QApplication>
#include <QMessageBox>

// 1. 생성자 구현
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    initGraphData();
    setupUI();
}

// 2. 고정된 그래프 데이터 초기화
void MainWindow::initGraphData() {
    CityNode seoul{"서울", {
        {"KE701", "도쿄", 350000, "2시간 20분"},
        {"KE081", "뉴욕", 1500000, "14시간"}
    }};
    
    CityNode tokyo{"도쿄", {
        {"JL092", "서울", 320000, "2시간 25분"},
        {"AA176", "로스앤젤레스", 1200000, "10시간"}
    }};

    CityNode paris{"파리", {
        {"AF264", "서울", 1400000, "12시간"},
        {"LH103", "도쿄", 1600000, "13시간"}
    }};

    flightGraph["서울"] = seoul;
    flightGraph["도쿄"] = tokyo;
    flightGraph["파리"] = paris;
}

// 3. GUI 레이아웃 설정
void MainWindow::setupUI() {
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    resize(600, 400);
    setWindowTitle("항공권 조회 및 예매 시스템");

    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    QVBoxLayout *leftLayout = new QVBoxLayout();
    QVBoxLayout *rightLayout = new QVBoxLayout();

    leftLayout->addWidget(new QLabel("출발 도시 선택 (노드)"));
    cityListWidget = new QListWidget();
    for (auto const& [cityName, node] : flightGraph) {
        cityListWidget->addItem(cityName);
    }
    leftLayout->addWidget(cityListWidget);

    rightLayout->addWidget(new QLabel("운항 항공편 조회 (간선)"));
    flightListWidget = new QListWidget();
    rightLayout->addWidget(flightListWidget);

    bookButton = new QPushButton("선택한 항공편 예매하기");
    rightLayout->addWidget(bookButton);

    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addLayout(rightLayout, 2);

    connect(cityListWidget, &QListWidget::itemClicked, this, &MainWindow::onCityClicked);
    connect(bookButton, &QPushButton::clicked, this, &MainWindow::onBookFlightClicked);
}

// 4. 노드 클릭 시 항공편(간선) 조회
void MainWindow::onCityClicked(QListWidgetItem *item) {
    flightListWidget->clear();
    QString selectedCity = item->text();

    if (flightGraph.find(selectedCity) != flightGraph.end()) {
        const auto& flights = flightGraph[selectedCity].flights;
        for (const auto& flight : flights) {
            QString flightInfo = QString("[%1] %2 행 | 가격: %3원 | 소요시간: %4")
                                 .arg(flight.flightNumber)
                                 .arg(flight.destination)
                                 .arg(flight.price)
                                 .arg(flight.duration);
            flightListWidget->addItem(flightInfo);
        }
    }
}

// 5. 예매 버튼 클릭 시 팝업
void MainWindow::onBookFlightClicked() {
    QListWidgetItem *selectedFlight = flightListWidget->currentItem();
    if (!selectedFlight) {
        QMessageBox::warning(this, "알림", "예매할 항공편을 먼저 선택해주세요.");
        return;
    }
    QMessageBox::information(this, "예매 완료", "항공편 예매가 성공적으로 완료되었습니다!");
}

// 6. 프로그램 실행 메인 함수 (★이 부분이 누락되면 실행되지 않습니다)
int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}