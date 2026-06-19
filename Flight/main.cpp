#include "MainWindow.h"
#include <QApplication>
#include <QMessageBox>

// ====================================================================
// 1. 생성자 구현
// ====================================================================
// MainWindow 클래스가 생성될 때 호출되며, 데이터 세팅과 UI 배치를 차례로 수행합니다.
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    initGraphData(); // 그래프 형태의 인접 리스트 데이터 초기화
    setupUI();       // 창 크기, 컴포넌트 생성 및 레이아웃 배치
}

// ====================================================================
// 2. 고정된 그래프 데이터 초기화 (자료구조 적용 구역)
// ====================================================================
// 도시 이름은 '노드(Node)'가 되고, 각 도시에서 뻗어나가는 항공 노선은 '간선(Edge)'이 됩니다.
void MainWindow::initGraphData() {
    // [서울 노드 구성] 출발지: 서울 / 연결된 간선: 도쿄행, 뉴욕행 항공편 배열
    CityNode seoul{"서울", {
        {"KE701", "도쿄", 350000, "2시간 20분"},
        {"KE081", "뉴욕", 1500000, "14시간"}
    }};
    
    // [도쿄 노드 구성] 출발지: 도쿄 / 연결된 간선: 서울행, 로스앤젤레스행 항공편 배열
    CityNode tokyo{"도쿄", {
        {"JL092", "서울", 320000, "2시간 25분"},
        {"AA176", "로스앤젤레스", 1200000, "10시간"}
    }};

    // [파리 노드 구성] 출발지: 파리 / 연결된 간선: 서울행, 도쿄행 항공편 배열
    CityNode paris{"파리", {
        {"AF264", "서울", 1400000, "12시간"},
        {"LH103", "도쿄", 1600000, "13시간"}
    }};

    // 생성한 도시 노드 구조체들을 연상 배열인 flightGraph(std::map)에 Key-Value 쌍으로 삽입합니다.
    flightGraph["서울"] = seoul;
    flightGraph["도쿄"] = tokyo;
    flightGraph["파리"] = paris;
}

// ====================================================================
// 3. GUI 레이아웃 설정 (화면 디자인 및 이벤트 핸들러 바인딩)
// ====================================================================
void MainWindow::setupUI() {
    // 메인 윈도우의 기준 축이 될 중앙 기본 위젯(Central Widget) 할당
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    resize(600, 400); // 창의 초기 해상도 크기를 600x400으로 조절
    setWindowTitle("항공권 조회 및 예매 시스템"); // 상단 타이틀 제목 설정

    // 전체 레이아웃 틀: 가로 정렬 방식(QHBoxLayout)
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    // 왼쪽 구역: 세로 정렬 방식(QVBoxLayout) -> 도시 선택 노드용
    QVBoxLayout *leftLayout = new QVBoxLayout();
    // 오른쪽 구역: 세로 정렬 방식(QVBoxLayout) -> 항공편 목록 및 버튼용
    QVBoxLayout *rightLayout = new QVBoxLayout();

    // --- [왼쪽 구성] 출발 도시 목록 창 ---
    leftLayout->addWidget(new QLabel("출발 도시 선택 (노드)"));
    cityListWidget = new QListWidget(); // 도시 리스트 위젯 인스턴스 생성
    // 맵(flightGraph)에 삽입된 모든 도시 쌍을 돌며 Key값(도시 이름)만 목록 항목에 삽입
    for (auto const& [cityName, node] : flightGraph) {
        cityListWidget->addItem(cityName);
    }
    leftLayout->addWidget(cityListWidget);

    // --- [오른쪽 구성] 운항 노선 결과 창 & 예매 기능 버튼 ---
    rightLayout->addWidget(new QLabel("운항 항공편 조회 (간선)"));
    flightListWidget = new QListWidget(); // 항공편 상세 정보 리스트 위젯 생성
    rightLayout->addWidget(flightListWidget);

    bookButton = new QPushButton("선택한 항공편 예매하기"); // 예매 작동 버튼 생성
    rightLayout->addWidget(bookButton);

    // 전체 가로 레이아웃 공간에 왼쪽과 오른쪽 구역 레이아웃을 1 : 2 비율 크기로 분할 배치
    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addLayout(rightLayout, 2);

    // --- 시그널(Signal)과 슬롯(Slot) 매핑 인터페이스 연결 ---
    // 도시 리스트의 아이템을 '클릭'하는 신호가 오면 -> onCityClicked 함수 호출
    connect(cityListWidget, &QListWidget::itemClicked, this, &MainWindow::onCityClicked);
    // 예매 버튼을 '클릭'하는 신호가 오면 -> onBookFlightClicked 함수 호출
    connect(bookButton, &QPushButton::clicked, this, &MainWindow::onBookFlightClicked);
}

// ====================================================================
// 4. 이벤트 핸들러: 특정 노드(도시) 선택 시 상세 항공편(간선) 데이터 출력
// ====================================================================
void MainWindow::onCityClicked(QListWidgetItem *item) {
    flightListWidget->clear(); // 다른 도시로 변경되었으므로 우측 노선 판넬을 한 번 비워줌
    QString selectedCity = item->text(); // 사용자가 선택한 아이템의 문자열(도시명) 추출

    // 선택된 도시 키 값이 그래프 맵(flightGraph) 안에 실재하는지 안전하게 체크
    if (flightGraph.find(selectedCity) != flightGraph.end()) {
        // 일치하는 도시 노드 내에 포함된 모든 항공편(간선) 동적 배열 참조
        const auto& flights = flightGraph[selectedCity].flights;
        // 배열을 순회하며 상세 규격 정보 포맷에 맞춰 텍스트 문자열로 가공
        for (const auto& flight : flights) {
            QString flightInfo = QString("[%1] %2 행 | 가격: %3원 | 소요시간: %4")
                                 .arg(flight.flightNumber)
                                 .arg(flight.destination)
                                 .arg(flight.price)
                                 .arg(flight.duration);
            flightListWidget->addItem(flightInfo); // 완성된 정보를 우측 항공편 리스트 항목에 표출
        }
    }
}

// ====================================================================
// 5. 이벤트 핸들러: 예매하기 버튼 조작 시 결과 창 메시지 박스 알림 팝업
// ====================================================================
void MainWindow::onBookFlightClicked() {
    // 우측 리스트 위젯에서 사용자가 현재 커서로 선택 중인 항공 노선 정보 아이템 획득
    QListWidgetItem *selectedFlight = flightListWidget->currentItem();
    
    // 예외 방어선: 항공편 목록을 선택하지 않은 채 버튼을 누른 경우 예방 경고 출력 후 조기 탈출
    if (!selectedFlight) {
        QMessageBox::warning(this, "알림", "예매할 항공편을 먼저 선택해주세요.");
        return;
    }
    // 노선이 올바르게 잡혀있다면 성공 인포메이션 알림 창 팝업
    QMessageBox::information(this, "예매 완료", "항공편 예매가 성공적으로 완료되었습니다!");
}

// ====================================================================
// 6. 메인 프로그램 제어 엔트리 함수
// ====================================================================
int main(int argc, char *argv[]) {
    QApplication a(argc, argv); // Qt 커널 엔진 및 그래픽 시스템 리소스 환경 초기화
    MainWindow w;               // 메인 윈도우 인스턴스화 (생성자와 함수 연쇄 자동 구동)
    w.show();                   // 디스플레이 화면에 메인 프레임 가시화
    return a.exec();            // 사용자가 창을 수동으로 닫기 전까지 백그라운드 이벤트 루프를 무한 홀딩 및 가동
}