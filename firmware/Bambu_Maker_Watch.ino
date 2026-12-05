#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>

// 1. XIAO ESP32-C3 LCD 핀 설정 (SCL=D8, SDA=D10 자동 연결)
#define TFT_CS   -1  // CS 핀 없음
#define TFT_DC    D2
#define TFT_RST   D1
#define TFT_BLK   D3 // 백라이트 제어 핀 (배터리 절약용)

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

// 2. 로터리 엔코더(용두) 핀 설정
#define ENC_CLK   D4
#define ENC_DT    D5
#define ENC_SW    D6

// 3. 컬러 정의 (RGB565)
#define BAMBU_GREEN 0x0568  // #00AE42 (배경 및 시침·분침 컬러)
#define PURE_WHITE  0xFFFF  // 로고 기둥 및 외곽 숫자 컬러
#define ACCENT_RED  0xF800  // 시간 조절 모드 표시 점

// 4. 시간 및 상태 변수 (부팅 시 8시 20분 = 시그니처 뱀부랩 로고 구도!)
int hours = 8;
int minutes = 20;
int seconds = 0;

bool isAdjustMode = true;  // 부팅 직후 바로 용두를 돌려 시간 조절 가능
bool isScreenOn = true;    // 화면 ON/OFF 상태

int lastClkState;
unsigned long lastTick = 0;

// 버튼(용두 클릭) 감지용 변수
unsigned long buttonDownTime = 0;
bool buttonPressed = false;
bool longPressHandled = false;

void setup() {
  pinMode(TFT_BLK, OUTPUT);
  digitalWrite(TFT_BLK, HIGH); // 부팅 시 화면 ON

  pinMode(ENC_CLK, INPUT_PULLUP);
  pinMode(ENC_DT, INPUT_PULLUP);
  pinMode(ENC_SW, INPUT_PULLUP);
  lastClkState = digitalRead(ENC_CLK);

  tft.init(240, 240, SPI_MODE3);
  tft.setRotation(0); // 케이스 조립 방향에 맞게 0~3 조절
  // tft.invertDisplay(true); // 색상 반전 시 주석 해제

  drawStaticDial();
  updateHands();
}

void loop() {
  // 1. 용두 버튼 처리 (짧게 누르기 vs 1.5초 길게 누르기)
  int swState = digitalRead(ENC_SW);

  if (swState == LOW && !buttonPressed) {
    buttonPressed = true;
    buttonDownTime = millis();
    longPressHandled = false;
  }

  // 1.5초 이상 길게 누르면 -> 시간 재조절 모드 진입
  if (buttonPressed && !longPressHandled && (millis() - buttonDownTime >= 1500)) {
    longPressHandled = true;
    if (!isScreenOn) {
      isScreenOn = true;
      digitalWrite(TFT_BLK, HIGH);
    }
    isAdjustMode = true;
    updateHands();
  }

  // 버튼을 뗐을 때 -> 짧게 누른 경우 처리
  if (swState == HIGH && buttonPressed) {
    if (!longPressHandled && (millis() - buttonDownTime > 50)) {
      if (isAdjustMode) {
        // 시간 조절 완료 -> 시계 시작!
        isAdjustMode = false;
        seconds = 0;
        updateHands();
      } else {
        // 평상시 -> 화면 ON / OFF 토글 (배터리 절약)
        isScreenOn = !isScreenOn;
        digitalWrite(TFT_BLK, isScreenOn ? HIGH : LOW);
        if (isScreenOn) {
          updateHands();
        }
      }
    }
    buttonPressed = false;
  }

  // 2. 용두 회전 감지 (조절 모드일 때만 시침·분침 연동 이동)
  int currentClkState = digitalRead(ENC_CLK);
  if (currentClkState != lastClkState && currentClkState == LOW) {
    if (isAdjustMode) {
      if (digitalRead(ENC_DT) != currentClkState) {
        // 시계 방향 (+1분)
        minutes++;
        if (minutes >= 60) {
          minutes = 0;
          hours = (hours + 1) % 12;
        }
      } else {
        // 반시계 방향 (-1분)
        minutes--;
        if (minutes < 0) {
          minutes = 59;
          hours = (hours + 11) % 12;
        }
      }
      updateHands();
    }
  }
  lastClkState = currentClkState;

  // 3. 평상시 시간 흐름 (실제 시간 1초 = 1000ms)
  if (!isAdjustMode && (millis() - lastTick >= 1000)) {
    lastTick = millis();
    seconds++;
    if (seconds >= 60) {
      seconds = 0;
      minutes++;
      if (minutes >= 60) {
        minutes = 0;
        hours = (hours + 1) % 12;
      }
      if (isScreenOn) {
        updateHands();
      }
    }
  }
}

// 깔끔한 두 줄 수직 기둥 로고 배경 그리기
void drawBambuLogo() {
  tft.fillRect(62, 42, 52, 156, PURE_WHITE);
  tft.fillRect(126, 42, 52, 156, PURE_WHITE);
}

// 디스플레이 맨 외곽에 12, 3, 6, 9 흰색 숫자 배치
void drawOuterNumbers() {
  tft.setTextColor(PURE_WHITE);
  tft.setTextSize(3);
  
  tft.setCursor(103, 6);   tft.print("12");
  tft.setCursor(112, 212); tft.print("6");
  tft.setCursor(216, 109); tft.print("3");
  tft.setCursor(8, 109);   tft.print("9");
}

void drawStaticDial() {
  tft.fillScreen(BAMBU_GREEN);
  drawBambuLogo();
  drawOuterNumbers();
}

void updateHands() {
  float minAngle = minutes * 6.0;
  float hourAngle = ((hours % 12) + minutes / 60.0) * 30.0;

  // 1. 흰색 로고 기둥 복구
  drawBambuLogo();

  // 2. 시침 (순수 초록색, 굵음: 두께 18) & 분침 (순수 초록색, 날렵함: 두께 8)
  drawThickHand(hourAngle, 170, 18, BAMBU_GREEN);
  drawThickHand(minAngle, 170, 8, BAMBU_GREEN);

  // 3. 외곽 숫자(12, 3, 6, 9) 복구
  drawOuterNumbers();

  // 4. 시간 조절 모드일 때만 중앙에 빨간 점 표시 (시계 작동 시엔 숨김)
  if (isAdjustMode) {
    tft.fillCircle(120, 120, 4, ACCENT_RED);
  }
}

void drawThickHand(float angleDeg, int length, int width, uint16_t color) {
  float rad = (angleDeg - 90.0) * DEG_TO_RAD;
  float perpRad = rad + HALF_PI;

  int cx = 120;
  int cy = 120;
  int ex = cx + cos(rad) * length;
  int ey = cy + sin(rad) * length;

  float hw = width / 2.0;
  int dx = cos(perpRad) * hw;
  int dy = sin(perpRad) * hw;

  int x1 = cx + dx, y1 = cy + dy;
  int x2 = cx - dx, y2 = cy - dy;
  int x3 = ex - dx, y3 = ey - dy;
  int x4 = ex + dx, y4 = ey + dy;

  tft.fillTriangle(x1, y1, x2, y2, x3, y3, color);
  tft.fillTriangle(x1, y1, x3, y3, x4, y4, color);
}
