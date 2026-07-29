#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <vector>
#define btLeftH 26
#define btRightH 25
#define btLeftL 14
#define btRightL 27
#define btOk 13
#define btCancel 12
#define POTH 34
#define POTL 35

LiquidCrystal_I2C lcd = LiquidCrystal_I2C(0x27, 16, 2);
//0x27 = endereço do I2C, 16 colunas, 2 linhas

byte emptyPin[] = { 
  B11111,
  B10001,
  B10001,
  B10001,
  B11111,
  B00000,
  B00000,
  B00000
};
byte emptyPinP[] = {
  B11111,
  B10001,
  B10001,
  B10001,
  B11111,
  B00100,
  B01110,
  B00100
};
byte emptyPinN[] = {
  B11111,
  B10001,
  B10001,
  B10001,
  B11111,
  B00000,
  B01110,
  B00000
};
byte filledPin[] = {
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B00000,
  B00000,
  B00000
};
byte filledPinP[] = {
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B00100,
  B01110,
  B00100
};
byte filledPinN[] = {
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B00000,
  B01110,
  B00000
};
byte valley[] = {
  B01010,
  B01010,
  B01010,
  B01010,
  B01010,
  B00000,
  B00000,
  B00000
};

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.clear();
  Serial.begin(115200);
  lcd.print("Hello World");
  delay(100);
  lcd.setCursor(0, 1);

  pinMode(btLeftH, INPUT);
  pinMode(btRightH, INPUT);
  pinMode(btLeftL, INPUT);
  pinMode(btRightL, INPUT);
  pinMode(btOk, INPUT);
  pinMode(btCancel, INPUT);
  pinMode(POTH, INPUT);
  pinMode(POTL, INPUT);

  lcd.createChar(0, emptyPin);
  lcd.createChar(2, emptyPinN);
  lcd.createChar(4, emptyPinP);
  lcd.createChar(1, filledPin);
  lcd.createChar(3, filledPinN);
  lcd.createChar(5, filledPinP);
  lcd.createChar(6, valley);
  
  lcd.print("Setup End");
  delay(50);
  lcd.clear();
}


void loop() {
  
  static int repeat = 1;
  static float diameter=2.54; 
  static float littlebitDiameter = 0;
  static int littlebitRepeat = 0;
  static boolean select = 0;
  static level = 0;
  static int pinH[4] = {0, 0, 1, 0};
  static int pinL[4] = {0, 1, 0, 0};
  
  int button = outputBtPress(); // rightH + 2*leftH + 4*rightL + 8*leftL + 16*ok + 32*cancel;

  Serial.println(button);

  if(button != 0 && button < 16){
     select=!select;
     delay(50);
  }
  if(select == 0){
  lcd.setCursor(0,0);           
  lcd.print("   Protoboard   ");
  }else{
  lcd.setCursor(0,0);           
  lcd.print("     CUSTOM     ");
  }          

  lcd.setCursor(0,1);
  lcd.print("<<   SETUP    >>");




  if(button == 16 && select == 0){
    lcd.clear();
    level = 1;
  }
  switch(level){

    case 1:
          
      while(true){
        int button = outputBtPress();
        float diameterPOT = map(analogRead(POTH), 0, 4095, -300, 300);
        diameterPOT = diameterPOT/100;
        float repeatPOT = map(analogRead(POTL), 0, 4095, 1, 50);
         
       if(button == 2){//leftH
         littlebitDiameter = littlebitDiameter + 0.01;
        }else if(button == 1){ //rightH
          littlebitDiameter = littlebitDiameter - 0.01;
        }
          if(button == 8){//leftL
               littlebitRepeat--;
          }else if(button == 4){ //rightL
               littlebitRepeat++;
          }
          diameter = 2.54 + littlebitDiameter + diameterPOT;
          repeat = littlebitRepeat + repeatPOT;
          
          if (diameter < 0){
           diameter = 0;
          }
          if (repeat < 1){
             repeat = 1;
          } 
         
          lcd.setCursor(0,0);
          lcd.print("Diameter<");
          lcd.print(diameter); 
          lcd.print("mm>");
          lcd.setCursor(0,1);
          lcd.print("How many<");
          lcd.print(repeat);
          lcd.print(">");

          delay(50);
          
          if(button == 32){
            level--;
            break;
          }
        }
         
            lcd.clear();
            while(true){    
              
              lcd.setCursor(0,0);
              //prints protoboard
              lcd.write(2+pinH[0]);
              lcd.write(4+pinL[0]);
              lcd.write(' ');
              lcd.write(0+pinH[1]);
              lcd.write(0);
              lcd.write(0+pinL[1]);
              lcd.write(0);
              lcd.write(6);  //valley
              lcd.write(0+pinH[2]);
              lcd.write(0);
              lcd.write(0+pinL[2]);
              lcd.write(0);
              lcd.write(' ');
              lcd.write(2+pinH[3]);
              lcd.write(4+pinL[3]);

              int i;
              int button = outputBtPress();
              lcd.println(button);
              if(button!=0){
              if(button == 1){//rightH
               for(int i=0;i<3;i++){
                if(pinH[i]==1){
                  pinH[i]=0;
                  pinH[i++]=1;
                }
               }
              }
              if(button == 2){//leftH
               for(int i=0;i>0;i++){
                if(pinH[i]==1){
                  pinH[i]=0;
                  pinH[i--]=1;
                }
               }
              }
              if(button == 4){//rightL
                if(pinL[i]==1){
                  pinL[i]=0;
                  pinL[i++]=1;
                }
              }
              if(button == 8){//leftL
               for(int i=0;i>0;i++){
                if(pinL[i]==1){
                  pinL[i]=0;
                  pinL[i--]=1;
                }
               }
              }

              if(button == 32){
                break;
              }
              }


            
            }  


              

            

              

          }
    }
  }
}


int outputBtPress(){ //Output the pressed button in a sum // Fix in case 2 or more buttons are pressed
    
  int rightH = digitalRead(btLeftH);
  int leftH = digitalRead(btRightH);
  int leftL = digitalRead(btLeftL);
  int rightL = digitalRead(btRightL);
  int ok = digitalRead(btOk);
  int cancel = digitalRead(btCancel);
   
    int sum = rightH + leftH + rightL + leftL + ok + cancel; 
    
    if (sum == 1){
    sum = rightH + 2*leftH + 4*rightL + 8*leftL + 16*ok + 32*cancel; 
    }else{
      sum=0;
    }
    
    return sum;
    
    /*
    0 = nothing pressed
    1 = up button
    2 = down button
    4 = left button
    8 = right button
    */
}
void selfDestruction(){

}