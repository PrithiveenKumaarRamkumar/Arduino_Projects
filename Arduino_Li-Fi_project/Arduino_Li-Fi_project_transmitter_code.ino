#include<LiquidCrystal.h>
#include<DHT.h>
#define heart_beat 3
#define DHT_SIGNAL 4
#define DHTTYPE DHT11
DHT dht(DHT_SIGNAL,DHTTYPE);
LiquidCrystal lcd(8,9,10,11,12,13);
unsigned int temperature,heart_level;
int heart();
void setup() {
 //setup code, to run once:
lcd.begin(16,2);
Serial.begin(9600);
dht.begin();
pinMode(heart_beat,INPUT);
lcd.clear(),lcd.setCursor(0,0),lcd.print("UNDER
WATER"),lcd.setCursor(0,1),lcd.print("COMMUNICATION");
delay(2000);
}
void loop() {
 //main code, to run repeatedly:
temperature = dht.readTemperature();
heart_level = heart();
lcd.clear(),lcd.setCursor(0,0),lcd.print("TEMPERATURE:"+String(te
mperature)),lcd.setCursor(0,1),lcd.print("HB:"+String(heart_level));
Serial.println("*"+String(temperature)+"#");
delay(2000);
Serial.println("@"+String(heart_level)+"#");
delay(2000);
Serial.println("PRITHIVEEN");
if(temperature>40)
{
lcd.clear(),lcd.setCursor(0,0),lcd.print("TEMPERATURE"),
lcd.setCursor(0,1),lcd.print("HIGH");
Serial.println("TEMPERATURE HIGH");
delay(2000);
}
if(heart_level>90)
{
lcd.clear(),lcd.setCursor(0,0),lcd.print("HEART"),lcd.setCursor(0,1),l
cd.print("ABNORMAL");
Serial.println("HEART ABNORMAL");
delay(2000);
}
}
int heart()
{
 int j = 120;
 int i = 0;
 while (j > 0)
 {
 if (digitalRead(heart_beat) == LOW)
 i++;
 j--;
delay(14);
}
 return i;
 }
