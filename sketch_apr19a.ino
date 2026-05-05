#include <NewPing.h>
#define MAX_DISTANCE 100   // IN CM

NewPing RIGHT_SONIC( RIGHT_TRIG , RIGHT_ECHO , MAX_DISTANCE );
NewPing LEFT_SONIC( LEFT_TRIG , LEFT_ECHO , MAX_DISTANCE );

int currentSonic = 0;
unsigned long lasttime = 0;

int IN13_1=7;  //FOR LEFT MOTORS
int IN24_1=8;

int IN13_2=10;  //FOR RIGHT MOTORS
int IN24_2=11;

int ENA=6;   //FOR FOUR MOTORS
int ENB=9;

int LEFTIR=A1;   
int RIGHTIR=A0;  //FOR IR SENSORS
int BACKIR=A2;

int RIGHTTRIG=2;
int RIGHTECHO=3;     //FOR ULTRASONIC SENSOR
                     
int LEFTTRIG=4;
int LEFTECHO=5;
 
/*  long DURATION;
int DISTANCE; */  


void FORWARD(int SP)
{
  analogWrite(ENA ,SP);
  analogWrite(ENB ,SP);
  digitalWrite(IN13_1 ,HIGH);
  digitalWrite(IN24_1 ,LOW);
  digitalWrite(IN13_2 ,HIGH);
  digitalWrite(IN24_2 ,LOW);
}

void ATTACK()
{
  FORWARD(255); 
}

void BACKWARD(int SP)
{
  analogWrite(ENA ,SP);
  analogWrite(ENB ,SP);
  digitalWrite(IN13_1 ,LOW);
  digitalWrite(IN24_1 ,HIGH);
  digitalWrite(IN13_2 ,LOW);
  digitalWrite(IN24_2 ,HIGH);
}

void TURNRIGHT(int SP)
{
  analogWrite(ENA ,SP);
  analogWrite(ENB ,SP);
  digitalWrite(IN13_1 ,HIGH);
  digitalWrite(IN24_1 ,LOW);
  digitalWrite(IN13_2 ,LOW);
  digitalWrite(IN24_2 ,HIGH);
}

void TURNLEFT(int SP)
{
  analogWrite(ENA ,SP);
  analogWrite(ENB ,SP);
  digitalWrite(IN13_1 ,LOW);
  digitalWrite(IN24_1 ,HIGH);
  digitalWrite(IN13_2 ,HIGH);
  digitalWrite(IN24_2 ,LOW);
}

void SEARCH()
{
  TURNRIGHT(120);
}


/*
void STOPMOTORS()
{
  digitalWrite(IN1 ,LOW);
  digitalWrite(IN2 ,LOW);
  digitalWrite(IN3 ,LOW);
  digitalWrite(IN4 ,LOW);
}
*/


/* int GETDISTANCE()
{
  digitalWrite(TRIG ,LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG ,HIGH);
  delayMicroseconds(10);        // لو هنسخدم الطريقه العاديه للالتراسونيك
  digitalWrite(TRIG ,LOW);

  DURATION= PulseIN(ECHO ,HIGH ,20000);
  if(DURATION==0) return -1;

  return DURATION * (0.034/2);
} 
*/


void setup() 
{
  PinMode(IN13_1 ,OUTPUT);
  PinMode(IN24_1 ,OUTPUT);
  PinMode(IN13_2 ,OUTPUT);
  PinMode(IN24_2 ,OUTPUT);
 
  PinMode(ENA ,OUTPUT);
  PinMode(ENB ,OUTPUT);   

  PinMode(LEFTIR ,INPUT);
  PinMode(RIGHTIR ,INPUT);
  PinMode(BACKIR ,INPUT);

  PinMode(LEFTTRIG ,OUTPUT);
  PinMode(LEFTECHO ,INPUT);
  PinMode(RIGHTTRIG ,OUTPUT);
  PinMode(RIGHTECHO ,INPUT);

  Serial.begin(9600);
}

void loop()
{
  if ( millis() - lasttime >=50 )
  {
    if( currentSonic==0 ) 
    {
      int LEFTDIS = LEFT_SONIC.ping_cm();
      currentSonic = 1;
    }
    else
    {
      int RIGHTDIS = RIGHT_SONIC.ping_cm();
      currentSonic = 0;
    }
  }

  ir_L = digitalRead(LEFTIR);
  ir_R = digitalRead(RIGHTIR);
  digitalRead(BACKIR); 

  if( ir_L == LOW )
  { delayMicroseconds(1000)
    if (digitalRead(LEFTIR)==low)
    {
      TURNRIGHT();
    }}

  else if( ir_R==LOW )
  { 
    delayMicroseconds(1000);
    if( digitalRead(RIGHTIR)==LOW )
    {
      TURNLEFT();
    }}

  else if( BACKIR==LOW )
  {
    FORWARD(255);
  }

   //  DISTANCE= GETDISTANCE(); 
  
  if( ( LEFTDIS>0 && LEFTDIS<30 ) || ( RIGHTDIS>0 && RIGHTDIS<30 ) )
  {   ATTACK();   }
  else if (LEFTDIS>30 && LEFTDIS<60 ) || ( RIGHTDIS>30 && RIGHTDIS<60 ))
  {   
    FORWARD(200);
  }
  else
  {
    SEARCH();
  }
}






