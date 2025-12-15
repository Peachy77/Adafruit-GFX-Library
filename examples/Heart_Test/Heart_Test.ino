
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>


#define OLED_MOSI    11  // D1
#define OLED_CLK     13  // D0
#define OLED_DC      8
#define OLED_CS      10
#define OLED_RESET   9

// 初始化SSD1306显示对象（SPI）
Adafruit_SSD1306 display(128, 64, OLED_MOSI, OLED_CLK, OLED_DC, OLED_RESET, OLED_CS);

void setup() {
  Serial.begin(9600);
  Serial.println("Heart Drawing Test - SPI");
  
  // 初始化OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // 卡住
  }
  
  // 显示初始化信息
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println("Heart Test");
  display.display();
  delay(2000);
  
  testHeartShapes();
}

void testHeartShapes() {
  // 测试1: 不同大小的空心爱心
  display.clearDisplay();
  display.setCursor(10, 0);
  display.print("Outline Hearts");
  
  display.drawHeart(32, 25, 12, SSD1306_WHITE);  // 小爱心
  display.drawHeart(64, 25, 20, SSD1306_WHITE);  // 中爱心
  display.drawHeart(96, 25, 28, SSD1306_WHITE);  // 大爱心
  
  display.display();
  delay(3000);
  
  // 测试2: 不同大小的实心爱心
  display.clearDisplay();
  display.setCursor(10, 0);
  display.print("Filled Hearts");
  
  display.fillHeart(32, 25, 12, SSD1306_WHITE);
  display.fillHeart(64, 25, 20, SSD1306_WHITE);
  display.fillHeart(96, 25, 28, SSD1306_WHITE);
  
  display.display();
  delay(3000);
  
  // 测试3: 组合显示
  display.clearDisplay();
  display.setCursor(30, 0);
  display.print("Love Test");
  
  // 绘制一个爱心组合
  display.drawHeart(32, 40, 24, SSD1306_WHITE);
  display.fillHeart(96, 40, 24, SSD1306_WHITE);
  
  // 添加文字标签
  display.setCursor(20, 55);
  display.print("Outline");
  display.setCursor(85, 55);
  display.print("Filled");
  
  display.display();
  delay(3000);
  
  // 测试4: 动画效果 - 跳动的心脏
  for(int i = 0; i < 3; i++) {
    display.clearDisplay();
    display.setCursor(40, 0);
    display.print("Beating Heart");
    
    // 小
    display.fillHeart(64, 32, 15 + i*2, SSD1306_WHITE);
    display.display();
    delay(200);
    
    // 大
    display.clearDisplay();
    display.setCursor(40, 0);
    display.print("Beating Heart");
    display.fillHeart(64, 32, 18 + i*2, SSD1306_WHITE);
    display.display();
    delay(200);
  }
}

void loop() {
  // 演示模式：循环显示不同测试
  static uint8_t testNum = 0;
  
  switch(testNum) {
    case 0:
      display.clearDisplay();
      display.fillHeart(random(20, 108), random(20, 44), random(8, 25), SSD1306_WHITE);
      display.setCursor(45, 55);
      display.print("Random");
      break;
      
    case 1:
      display.clearDisplay();
      for(int i = 0; i < 5; i++) {
        display.drawHeart(25 + i*20, 32, 10, SSD1306_WHITE);
      }
      display.setCursor(40, 55);
      display.print("Hearts Line");
      break;
      
    case 2:
      display.clearDisplay();
      // 心形图案
      display.fillHeart(32, 20, 12, SSD1306_WHITE);
      display.fillHeart(96, 20, 12, SSD1306_WHITE);
      display.fillHeart(64, 44, 16, SSD1306_WHITE);
      display.setCursor(45, 55);
      display.print("Pattern");
      break;
  }
  
  display.display();
  delay(2000);
  
  testNum = (testNum + 1) % 3;
}