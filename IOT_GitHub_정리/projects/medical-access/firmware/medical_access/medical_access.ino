#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <SPI.h>
#include <MFRC522.h>
#include "config.h"
const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;
const char* mqtt_server = MQTT_HOST;
MFRC522 rfid(5,22);
WiFiClient net;
PubSubClient client(net);
bool inUse=false, locked=false, lastButton=HIGH;
unsigned long startTime=0, redUntil=0, lastReconnect=0;
const String allowedUID = ALLOWED_UID;
// 상태와 인증 이벤트를 JSON으로 전송
void sendData(const char* topic, String uid, String user,
String result, unsigned long duration=0) {
JsonDocument doc;
doc["device"]="device01"; doc["uid"]=uid;
doc["user"]=user; doc["result"]=result;
doc["status"]=inUse?"in_use":(locked?"locked":"idle");
doc["locked"]=locked; doc["duration"]=duration;
char buffer[512]; serializeJson(doc,buffer);
client.publish(topic,buffer); Serial.println(buffer);
}
// 관리자 명령: 신규 사용만 차단
void callback(char* topic, byte* payload, unsigned int len) {
String cmd="";
for(unsigned int i=0;i<len;i++) cmd+=(char)payload[i];
if(cmd=="LOCK") locked=true;
else if(cmd=="UNLOCK") locked=false;
else return;
sendData("medical/device01/status","",inUse?"User A":"none",locked?"locked":"unlocked");
}
void reconnectMQTT(){
if(WiFi.status()!=WL_CONNECTED) return;
String id="medical_esp32_"+WiFi.macAddress();
if(client.connect(id.c_str())){
client.subscribe("medical/device01/control");
sendData("medical/device01/status","",inUse?"User A":"none","connected");
}
}
void setup(){
Serial.begin(115200); SPI.begin(18,19,23,5); rfid.PCD_Init();
pinMode(4,INPUT_PULLUP); pinMode(16,OUTPUT); pinMode(17,OUTPUT);
digitalWrite(16,LOW); digitalWrite(17,LOW);
WiFi.mode(WIFI_STA); WiFi.setAutoReconnect(true);
WiFi.begin(ssid,password);
client.setServer(mqtt_server,1883); client.setCallback(callback);
client.setBufferSize(512); client.setSocketTimeout(2);
}
void loop(){
if(!client.connected() && millis()-lastReconnect>=5000){
lastReconnect=millis(); reconnectMQTT();
}
client.loop();
digitalWrite(16,inUse);
digitalWrite(17,(locked&&!inUse)||(redUntil!=0&&(int32_t)(redUntil-millis())>0));
// 종료 버튼 하강 변화 감지
bool button=digitalRead(4);
if(lastButton==HIGH && button==LOW && inUse){
unsigned long duration=(millis()-startTime)/1000;
inUse=false; redUntil=0;
sendData("medical/device01/status",allowedUID,"User A","end",duration);
delay(50);
}
lastButton=button;
if(!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;
String uid="";
for(byte i=0;i<rfid.uid.size;i++){
if(rfid.uid.uidByte[i]<0x10) uid+="0";
uid+=String(rfid.uid.uidByte[i],HEX);
}
uid.toUpperCase();
// 권한 판별 및 상태 변경
String result;
if(uid!=allowedUID){result="failure"; redUntil=millis()+2000;}
else if(locked){result="blocked"; redUntil=millis()+2000;}
else if(inUse) result="busy";
else {inUse=true; startTime=millis(); redUntil=0; result="success";}
sendData("medical/device01/auth",uid,uid==allowedUID?"User A":"Unknown",result);
rfid.PICC_HaltA(); rfid.PCD_StopCrypto1();
}
