#include<LiquidCrystal.h>
LiquidCrystal lcd(8, 9, 10, 11, 12, 13);
#define buzzer 3
String data;
char inchar;
int hb;
void setup() {
 //setup code,to run once:
 Serial.begin(9600);
 lcd.begin(16, 2);
 pinMode(buzzer, OUTPUT);
 lcd.clear(), lcd.setCursor(0, 0), lcd.print("UNDER WATER"),
lcd.setCursor(0, 1), lcd.print("COMMUNICATION");
 delay(2000);
}
void loop() {
 // main code, to run repeatedly:
 lcd.clear();
 lcd.setCursor(0, 1);
 while (Serial.available() > 0)
 {
 inchar = Serial.read();
 if (inchar == '*')
  {
 while (Serial.available() > 0)
 {
 inchar=' ';
 // Serial.print("text");
 char d = Serial.read();
 if (d == '#')
 {
 break;
 }
 data += d;
 Serial.println(data);
 }
 lcd.setCursor(0, 0); lcd.print("TEMP:" + data + " ");
 }
 if (inchar == '@')
 {
 while (Serial.available() > 0)
 {
 inchar=' ';
 // Serial.print("text");
 char d = Serial.read();
 if (d == '#')
 {
 break;
 }
 data += d;
 Serial.println(data);
 }
 lcd.setCursor(8, 0); lcd.print("HB:"+data);
 hb=data.toInt();
 //hb=string to int(data);
 if(hb>90){
 lcd.clear();
 lcd.setCursor(0, 1); lcd.print("HB:"+String(hb));
 digitalWrite(buzzer,HIGH);
 lcd.setCursor(0,0),lcd.print("HEART ABNORMAL");
 delay(2000);
 lcd.clear();
 digitalWrite(buzzer,LOW);
 }
 }
}
 }
 delay(2000);
 digitalWrite(buzzer,LOW);
 lcd.clear();
 data = ' ';
 inchar = ' ';
}
