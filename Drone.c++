/* ESP32 WiFi Scanning example */
 
#include "Servo.h"
#include "RTClib.h"
int Gpwm=0;//DIREITA 34
int Rpwm=0;//ESQUERDA 13 
int Spwm=0;//CIMA 2 
int Cpwm=0;//BAIXO 18
int F=0;//FRENTE
int A=0;//TRÁS
//int S=0;POTENCIOMETRO
int D=0;
char M='0';

Servo esc1;
Servo esc2;
Servo esc3;
Servo esc4;

void setup()
 {
  //Esquerda
  esc1.attach(11);
  //Direita
  esc2.attach(10);
  //Esquerda
  esc3.attach(5);
  //Direita
  esc4.attach(3);
  //pinMode(26,OUTPUT);
  Serial.begin(115200);
  Serial.println("Initializing ...");
  Serial.println("Setup done!");
  esc1.writeMicroseconds(Gpwm);
  esc2.writeMicroseconds(Cpwm);
  esc3.writeMicroseconds(Rpwm);
  esc4.writeMicroseconds(Spwm);
}
void loop()
 {
// G=digitalRead();
 //R=digitalRead();
 //L=digitalRead();
 //C=digitalRead();
 //F=digitalRead();
 //A=digitalRead();
 if (Serial.available())
 {M=Serial.parseInt();
 Serial.print(M);}
 //S=analogRead(26);
 //D=map(S,0,1023,0,255);
 Serial.println(D);
if (M=='F')
 {
//frente
frente();
 }
 if (M=='B')
 {
//trás
tras();
 }
 if (M=='L')
 {
//esquerda
esquerda();
 }
 if (M=='R')
 {
//direita
direita();
 }
 if (M=='X')
 {
//aterrisar
aterrisar();
 }
 if (M=='V')
 {
//aterrisar
cima();
 }
 }
  void cima()
 {
 Gpwm=Gpwm+20;
 esc1.writeMicroseconds(Gpwm);
 Cpwm=Cpwm+20;
 esc2.writeMicroseconds(Cpwm);
 Rpwm=Rpwm+20;
 esc3.writeMicroseconds(Gpwm);
 Spwm=Spwm+20;
 esc4.writeMicroseconds(Cpwm);
 delay(100);
 }
   void frente()
 {
 Rpwm=Rpwm+20;
 esc3.writeMicroseconds(Rpwm);
 Spwm=Spwm+20;
 esc4.writeMicroseconds(Spwm);
 delay(100);
 Rpwm=Rpwm-20;
 esc3.writeMicroseconds(Rpwm);
 Spwm=Spwm-20;
 esc4.writeMicroseconds(Spwm);
 }
   void tras()
 {
 Gpwm=Gpwm+20;
 esc1.writeMicroseconds(Gpwm);
 Cpwm=Cpwm+20;
 esc2.writeMicroseconds(Cpwm);
 delay(100);
 Gpwm=Gpwm-20;
  esc1.writeMicroseconds(Gpwm);
 Cpwm=Cpwm-20;
  esc2.writeMicroseconds(Cpwm);
 }
  void esquerda()
 {
 Spwm=Spwm+20;
 Cpwm=Cpwm+20;
 delay(100);
 Spwm=Spwm-20;
 Cpwm=Cpwm-20;
 }
  void direita()
 {
 Gpwm=Gpwm+20;
 Rpwm=Rpwm+20;
 delay(100);
 Gpwm=Gpwm-20;
 Rpwm=Rpwm-20;
 }
  void aterrisar()
 {
 Gpwm=Gpwm-20;
 esc1.writeMicroseconds(Gpwm);
 Cpwm=Cpwm-20;
 esc2.writeMicroseconds(Cpwm);
 Rpwm=Rpwm-20;
 esc3.writeMicroseconds(Gpwm);
 Spwm=Spwm-20;
 esc4.writeMicroseconds(Cpwm);
 delay(100);
 }