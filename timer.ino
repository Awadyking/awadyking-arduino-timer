#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#define NOTE_C6 1047
#define NOTE_D6 1157
#define NOTE_E6 1319
#define NOTE_F6 1397
#define NOTE_G6 1568
#define NOTE_A6 1760
#define NOTE_B6 1976
#define NOTE_C7 2093
#define SCREEN_WIDTH 128     
#define SCREEN_HEIGHT 64
#define FRAME_DELAY (42)
#define FRAME_WIDTH (48)
#define FRAME_HEIGHT (48)
Adafruit_SSD1306 display(128, 64, &Wire, -1);


//timer
unsigned long previousMillis = 0;
unsigned long interval = 1000;

//values

int setAlarm = 1;
int setTimer = 1;
int time = 0;
int CV = 1;
int cvMode = 0;
int UnitMode = 0;
String Unit  = "S";
int selected = 0;
String Mode = "None";
int timer_value_selected = 0;
int timer_values[6] = {0 , 0 , 0 , 0 , 0 , 0};

//condition
int isStart = 1;
int isPlus = 0;
int isReset = 0;
int ismains = 0;
int isCV = 0;
int isUnit = 0;
int isok = 0;
int  isFinish = 0 ;
int isBz = 0 ;
int is_timer_stoped = 0;


//pins
int plusPin = 8;
int mainsPin = 6;
int ResetPin = 4;
int cvPin = 2;
int okPin = 12;
int UnitPin = 10;
int bzPin = 9;


void displaymenu(void) {

isPlus = digitalRead(plusPin);


    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(12, 0);
    display.println(F("Choose Your Mode"));
    display.println("");
   
if (isPlus == LOW || ismains == LOW) {
   delay(200);
   if(selected == 0){selected = 1;}
   else if(selected == 1){selected = 0;}

}
     if(selected == 1){

        display.setTextSize(2);
        display.setCursor(22, 20);
        display.setTextColor(SSD1306_WHITE);
        display.println(" Timer ");
        display.setCursor(22, 40);
        display.setTextColor( SSD1306_BLACK, SSD1306_WHITE);
        display.println(" Alarm ");
     }
     else{
        display.setTextSize(2);
        display.setCursor(22, 20);
        display.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
        display.println(" Timer ");
        display.setCursor(22, 40);
        display.setTextColor(  SSD1306_WHITE);
        display.println(" Alarm ");
      }

  display.display();
}



void setup() {

display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(2);
  display.setCursor(17, 25);
  display.println("Hello !");
  display.display();

  pinMode(plusPin, INPUT_PULLUP);
  pinMode(mainsPin, INPUT_PULLUP);
  pinMode(ResetPin, INPUT_PULLUP);
  pinMode(cvPin, INPUT_PULLUP);
  pinMode(okPin , INPUT_PULLUP);
  pinMode(UnitPin , INPUT_PULLUP);
  pinMode(bzPin,OUTPUT);
}



void loop() {
  isPlus = digitalRead(plusPin);
  ismains = digitalRead(mainsPin);
  isReset = digitalRead(ResetPin);
  isCV = digitalRead(cvPin);
  isok = digitalRead(okPin);
  isUnit = digitalRead(UnitPin);


  if (isStart == 1) {
tone(bzPin, NOTE_A6, 500);
delay(500);
tone(bzPin, NOTE_B6, 500);
delay(500);
tone(bzPin, NOTE_G6, 500);
delay(500);
tone(bzPin, NOTE_A6, 500);
delay(500);
tone(bzPin, NOTE_B6, 500);
delay(200);
tone(bzPin, NOTE_C7, 500);
delay(300);
tone(bzPin, NOTE_B6, 500);
delay(500);
tone(bzPin, NOTE_G6, 500);
delay(500);
tone(bzPin, NOTE_A6, 500);
delay(500);
tone(bzPin, NOTE_B6, 500);
delay(200);
tone(bzPin, NOTE_C7, 500);
delay(300);
tone(bzPin, NOTE_B6, 500);
delay(500);
tone(bzPin, NOTE_A6, 500);
delay(500);
tone(bzPin, NOTE_G6, 500);
delay(500);
tone(bzPin, NOTE_A6, 500);
delay(500);
isStart = 0;
  }


  if (isStart == 0) {

  if(Mode == "None"){
    displaymenu();
    if(isok == LOW){
        delay(200);
        if(selected == 0){Mode = "Timer";}
        else if(selected == 1){Mode = "Alarm";}
    }

  }
  else if(Mode == "Alarm"){
    display.setTextColor(SSD1306_WHITE);
      if (setAlarm == 1) {
      if (isok == LOW) { setAlarm = 0;}
      if (isPlus == LOW && time < 9900) { time = time + CV; }
      if (ismains == LOW && time < 9900 && time - CV > 0) { time = time - CV; }
      if (isCV == LOW) {
        cvMode = cvMode + 1;
        if (cvMode == 0) {
          CV = 1;
        } else if (cvMode == 1) {
          CV = 10;
        } else if (cvMode == 2) {
          CV = 30;
        } else if (cvMode == 3) {
          CV = 60;
        } else if (cvMode == 4) {
          CV = 100;
        } else if (cvMode == 5) {
          cvMode = 0;
          CV = 1;
        }
      }
            if (isUnit == LOW) {
        UnitMode = UnitMode + 1;
        if (UnitMode == 0) {
          Unit= "S";
          interval = 1000;
        } else if (UnitMode == 1) {
          Unit = "M";
          interval = 60000;
        } else if (UnitMode == 2) {
          Unit = "H";
          interval = 3600000;
        } else if (UnitMode == 3){
          Unit= "S";
          interval = 1000;
          UnitMode = 0;
        }
      }

      delay(100);
      display.clearDisplay();
      display.setTextSize(1);
      display.setTextSize(3);
      display.setCursor(15, 25);
      display.println("");
      display.setCursor(100, 25);
      display.setTextSize(3);
      display.println(Unit);
      display.setCursor(5, 57);
      display.setTextSize(1);
      display.println("Changing Value: ");
      display.setCursor(100, 57);
      display.setTextSize(1);
      display.println(CV);
      display.display();

      delay(100);
      display.clearDisplay();
      display.setTextSize(1);
      display.setTextSize(3);
      display.setCursor(15, 25);
      display.println(time);
      display.setCursor(100, 25);
      display.setTextSize(3);
      display.println(Unit);
      display.setCursor(5, 57);
      display.setTextSize(1);
      display.println("Changing Value: ");
      display.setCursor(100, 57);
      display.setTextSize(1);
      display.println(CV);
      display.display();

    } else {
   unsigned long currentMillis = millis(); 
  if (currentMillis - previousMillis >= interval && time > 0) {
    previousMillis = currentMillis;
    time = time - 1;
  }


      if(time == 0 && setAlarm == 0){
      isFinish = 1;
      delay(100);
        display.clearDisplay();
      display.setCursor(40, 20);
      display.setTextSize(2);
      display.println("Time");
      display.setCursor(15, 45);
      display.setTextSize(2);
      display.println("Finished");
        display.display();

      delay(100);
        display.clearDisplay();
      display.setCursor(40, 20);
      display.setTextSize(2);
      display.println("Time");
        display.display();

  if (currentMillis - previousMillis >= 500) {
    previousMillis = currentMillis;
    if(isBz == 0){digitalWrite(bzPin, HIGH); isBz = 1;}
    else if(isBz == 1){digitalWrite(bzPin, LOW);isBz = 0; }
  }

      }
  if(isFinish == 0){
      display.clearDisplay();
      display.setTextSize(1);
      display.setCursor(0, 0);
      display.setTextSize(3);
      display.setCursor(15, 25);
      display.println(time);
      display.setCursor(100, 25);
      display.setTextSize(3);
      display.println(Unit);
      display.setCursor(5, 57);
      display.setTextSize(1);
      display.println("Changing Value: ");
      display.setCursor(100, 57);
      display.setTextSize(1);
      display.println(CV);
      display.display();
      }
    }
    
    
    }else if (Mode == "Timer"){

if(setTimer == 1){

  if(timer_value_selected == 0){
      String Timer_str = String(timer_values[0]) + String(timer_values[1]) +":" + 
                        String(timer_values[2]) + String(timer_values[3]) + ":" + 
                        String(timer_values[4]) + String(timer_values[5]) ;

    delay(100);
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(45, 0);
    display.println(F("Timer"));
    display.setCursor(15, 25);
    display.setTextSize(2);
    display.println(Timer_str);
    display.display();


    delay(150);
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(45, 0);
    display.println(F("Timer"));
    display.setCursor(15, 25);
    display.setTextSize(2);
    display.println(" " + String(timer_values[1]) +":" + 
                        String(timer_values[2]) + String(timer_values[3]) + ":" + 
                        String(timer_values[4]) + String(timer_values[5]));
    display.display();
  
  }
  
  else if (timer_value_selected == 1) {
       String Timer_str = String(timer_values[0]) + String(timer_values[1]) +":" + 
                        String(timer_values[2]) + String(timer_values[3]) + ":" + 
                        String(timer_values[4]) + String(timer_values[5]) ;

    delay(100);
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(45, 0);
    display.println(F("Timer"));
    display.setCursor(15, 25);
    display.setTextSize(2);
    display.println(Timer_str);
    display.display();


    delay(150);
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(45, 0);
    display.println(F("Timer"));
    display.setCursor(15, 25);
    display.setTextSize(2);
    display.println( String(timer_values[0]) + " " +":" + 
                        String(timer_values[2]) + String(timer_values[3]) + ":" + 
                        String(timer_values[4]) + String(timer_values[5]));
    display.display();
  }
  
  else if (timer_value_selected == 2) {
       String Timer_str = String(timer_values[0]) + String(timer_values[1]) +":" + 
                        String(timer_values[2]) + String(timer_values[3]) + ":" + 
                        String(timer_values[4]) + String(timer_values[5]) ;

    delay(100);
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(45, 0);
    display.println(F("Timer"));
    display.setCursor(15, 25);
    display.setTextSize(2);
    display.println(Timer_str);
    display.display();


    delay(150);
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(45, 0);
    display.println(F("Timer"));
    display.setCursor(15, 25);
    display.setTextSize(2);
    display.println( String(timer_values[0]) + String(timer_values[1]) +":" + 
                        " " + String(timer_values[3]) + ":" + 
                        String(timer_values[4]) + String(timer_values[5]) );
    display.display();
  }
  
  else if (timer_value_selected == 3) {
       String Timer_str = String(timer_values[0]) + String(timer_values[1]) +":" + 
                        String(timer_values[2]) + String(timer_values[3]) + ":" + 
                        String(timer_values[4]) + String(timer_values[5]) ;

    delay(100);
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(45, 0);
    display.println(F("Timer"));
    display.setCursor(15, 25);
    display.setTextSize(2);
    display.println(Timer_str);
    display.display();


    delay(150);
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(45, 0);
    display.println(F("Timer"));
    display.setCursor(15, 25);
    display.setTextSize(2);
    display.println( String(timer_values[0]) + String(timer_values[1]) +":" 
                      + String(timer_values[2]) + " " + ":" + 
                        String(timer_values[4]) + String(timer_values[5]) );
    display.display();
  }
  
  
  else if (timer_value_selected == 4) {
       String Timer_str = String(timer_values[0]) + String(timer_values[1]) +":" + 
                        String(timer_values[2]) + String(timer_values[3]) + ":" + 
                        String(timer_values[4]) + String(timer_values[5]) ;

    delay(100);
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(45, 0);
    display.println(F("Timer"));
    display.setCursor(15, 25);
    display.setTextSize(2);
    display.println(Timer_str);
    display.display();


    delay(150);
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(45, 0);
    display.println(F("Timer"));
    display.setCursor(15, 25);
    display.setTextSize(2);
    display.println( String(timer_values[0]) + String(timer_values[1]) +":" + 
                        String(timer_values[2]) + String(timer_values[3]) + ":" + 
                        " " + String(timer_values[5]) );
    display.display();


  }
  
  
  else if (timer_value_selected == 5) {
       String Timer_str = String(timer_values[0]) + String(timer_values[1]) +":" + 
                        String(timer_values[2]) + String(timer_values[3]) + ":" + 
                        String(timer_values[4]) + String(timer_values[5]) ;

    delay(100);
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(45, 0);
    display.println(F("Timer"));
    display.setCursor(15, 25);
    display.setTextSize(2);
    display.println(Timer_str);
    display.display();


    delay(150);
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(45, 0);
    display.println(F("Timer"));
    display.setCursor(15, 25);
    display.setTextSize(2);
    display.println( String(timer_values[0]) + String(timer_values[1]) +":" + 
                        String(timer_values[2]) + String(timer_values[3]) + ":" + 
                        String(timer_values[4]) + " " );
    display.display();
  }


if(isCV == LOW){
if(timer_value_selected < 5){timer_value_selected = timer_value_selected +1;}
else{timer_value_selected = 0;}
}

if(isPlus == LOW){
    if(timer_value_selected == 0 || timer_value_selected == 1 || timer_value_selected == 3 || timer_value_selected == 5){
        if( timer_values[timer_value_selected] < 9){timer_values[timer_value_selected] =  timer_values[timer_value_selected] + 1;}
         else{timer_values[timer_value_selected] = 0 ;}
      }else{
        if( timer_values[timer_value_selected] < 5){timer_values[timer_value_selected] =  timer_values[timer_value_selected] + 1;}
         else{timer_values[timer_value_selected] = 0 ;}
      }

}

if(ismains == LOW) {
    if( timer_values[timer_value_selected] > 0){timer_values[timer_value_selected] = timer_values[timer_value_selected] - 1;}
}

if (isok == LOW) {setTimer = 0;}

}else{


if(isUnit == LOW){
  delay(150);
    if(is_timer_stoped == 0){is_timer_stoped = 1 ;}
}

if(isok == LOW){
  delay(150);
    if(is_timer_stoped == 1){is_timer_stoped = 0 ;}
}

if(is_timer_stoped == 0){
  delay(1000);
  String Hours_str = String(timer_values[0]) + String(timer_values[1]);
  String Min_str = String(timer_values[2]) + String(timer_values[3]);
  String Sec_str = String(timer_values[4]) + String(timer_values[5]);
  int Hours = Hours_str.toInt();
  int Min = Min_str.toInt();
  int Sec = Sec_str.toInt();

  if(Sec < 59){
    if(timer_values[5] < 9){timer_values[5] = timer_values[5] + 1;}
    else{
    timer_values[5] = 0;
    if(timer_values[4] < 5 ){timer_values[4] = timer_values[4] + 1;}
    }
  }else{
        timer_values[4] = 0;
        timer_values[5] = 0;
      if(Min < 59){
          if(timer_values[3] < 9){timer_values[3] = timer_values[3] + 1;}
           else{
              timer_values[3] = 0;
              if(timer_values[2] < 5 ){timer_values[2] = timer_values[2] + 1;}
            }
      }else {
        timer_values[2] = 0;
        timer_values[3] = 0;
          if(timer_values[1] < 9){timer_values[1] = timer_values[1] + 1;}
           else{
              timer_values[1] = 0;
             timer_values[0] = timer_values[0] + 1;
            
      }
      
      }


  }


    String Timer_str = String(timer_values[0]) + String(timer_values[1]) +":" + 
              String(timer_values[2]) + String(timer_values[3]) + ":" + 
              String(timer_values[4]) + String(timer_values[5]) ;

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(45, 0);
    display.println(F("Timer"));
    display.setCursor(15, 25);
    display.setTextSize(2);
    display.println(Timer_str);
    display.display();
}else{
    String Timer_str = String(timer_values[0]) + String(timer_values[1]) +":" + 
              String(timer_values[2]) + String(timer_values[3]) + ":" + 
              String(timer_values[4]) + String(timer_values[5]) ;

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(45, 0);
    display.println(F("Timer"));
    display.setCursor(15, 25);
    display.setTextSize(2);
    display.println(Timer_str);
    display.setTextSize(2);
    display.setCursor(9, 50);
    display.println("(Stopped)");
    display.display();

}



    
}






    }


}




if (isReset == LOW) {
 digitalWrite(bzPin, LOW);

previousMillis = 0;
interval = 1000;

//values
setAlarm = 1;
setTimer = 1;
time = 0;
CV = 1;
cvMode = 0;
UnitMode = 0;
Unit  = "S";

Mode = "None";
selected = 0;
timer_values[0] = 0;
timer_values[1] = 0;
timer_values[2] = 0;
timer_values[3] = 0;
timer_values[4] = 0;
timer_values[5] = 0;
timer_value_selected = 0;


//condition
 isStart = 1;
 isPlus = 0;
 isReset = 0;
 ismains = 0;
 isCV = 0;
 isUnit = 0;
 isok = 0;
 isBz = 0;
 isFinish = 0 ;
 is_timer_stoped = 0;

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(2);
  display.setCursor(17, 25);
  display.println("Hello !");
  display.display();

  }



}
