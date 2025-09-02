


////////////////////
////this is a 50 minute read time because it samples 4 times with 100 seconds between each reading
//////////////////
#define INTERVAL_MESSAGE 100000 //interval time units are milli seconds in arduino


#include <Button.h>
#include <Adafruit_GFX.h>  // Include core graphics library for the display
#include <Adafruit_SSD1306.h>  // Include Adafruit_SSD1306 library to drive the display

Adafruit_SSD1306 display(128, 64);  // Create display


//#include <Fonts/FreeMonoBold12pt7b.h>  // Add a custom font
#include <Fonts/FreeMono9pt7b.h>  // Add a custom font


//temp humidity
//#include <Wire.h>
//#include <Adafruit_Sensor.h>
//#include <Adafruit_BME280.h>



int temp = 20;
int pr = 1;
#define chamberVol 5.0

//#define SEALEVELPRESSURE_HPA (1013.25)
//Adafruit_BME280 bme;


//CO2 stuffs
#include <SoftwareSerial.h>
#include "cozir.h"
SoftwareSerial nss(7, 6); //Pin 2 is RX pin 3 is TX or 8 is RX 9 is TX
COZIR czr(nss);
#define sampleNO 4
double co2[sampleNO] = {99.0, 99.0, 99.0, 99.0};
double umol[sampleNO] = {0, 0, 0, 0};
int x[sampleNO] {0, (INTERVAL_MESSAGE / 1000), (INTERVAL_MESSAGE / 1000) * 2, ((INTERVAL_MESSAGE / 1000) * 3)  };
double xbar = (x[0], x[1] + x[2] + x[3]) / sampleNO; //units are seconds
int sx[sampleNO] = {pow((x[0] - xbar), 2), pow((x[1] - xbar), 2), pow(x[2] - xbar, 2), pow(x[3] - xbar, 2)};
double stdx = sqrt((sx[0] + sx[1] + sx[2] + sx[3]) / (sampleNO - 1)); //Standard Deviation x
double zx[sampleNO] = {(x[0] - xbar) / stdx, (x[1] - xbar) / stdx, (x[2] - xbar) / stdx, (x[3] - xbar) / stdx};
double r;
double slope;
void FLUX(double gas);

int c0;
//float c1 = 0;
//float slope = 0;

//internal clock

//double zx[4]= {-0.87,-0.29,0.29,0.87}; ///THIS NEEDS FIXED FOR NOW I JUST ENTERED THE VALUES I CALCULATED BY HAND FOR 15 MIN TIME STEPS USE -0.87,-0.29,0.29,0.87. FOR 10 SECONDS USE -1, -0.33,33,1


#define WARMUP 300000
//300000//warmup for 5 mins
//900000 // 15 min warmup
//1800000// 30 min warmup
int time_1 = 0;
unsigned long time_2 = 0;
//unsigned long time_3 = 0;

//void print_time(unsigned long time_millis);

//button
Button button = Button (2);
boolean val = 0;
int count = 1;


void setup()  // Start of setup
{
  //  Serial.begin(9600); // open serial port, set the baud rate to 9600 bps
  //Serial.println(xbar);
  //Serial.println(sx[0]);
  //Serial.println(sx[1]);
  //Serial.println("Time");
  //Serial.println(x[0]);
  //Serial.println(x[2]);
  //Serial.println(stdx);
  //analogReference(EXTERNAL);
  delay(100);  // This delay is needed to let the display to initialize
  //bme.begin(0x76);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);  // Initialize display with the I2C address of 0x3C

  display.clearDisplay();  // Clear the buffer

  display.setTextColor(WHITE);  // Set color of the text

  display.setRotation(0);  // Set orientation. Goes from 0, 1, 2 or 3

  display.setTextWrap(true);  // By default, long lines of text are set to automatically â€œwrapâ€� back to the leftmost column.
  // To override this behavior (so text will run off the right side of the display - useful for
  // scrolling marquee effects), use setTextWrap(false). The normal wrapping behavior is restored
  // with setTextWrap(true).

  display.dim(0);  //Set brightness (0 is maximun and 1 is a little dim)

  while (millis() < WARMUP )
  {
    display.clearDisplay();
    display.setCursor(0, 20);
    c0 = (czr.CO2() * 10);
    Serial.println(czr.CO2() * 10);

    display.println("irga warming up");
    display.print(czr.CO2() * 10);
    display.println(" PPM");
    display.display();
  }
  czr.CalibrateFreshAir();
  display.clearDisplay();
  display.setCursor(0, 20);
display.print("push button to take a reading ");

  display.display();
}  // End of setup






void loop()  // Start of loop
{
 // display.clearDisplay();
  
  
  //Serial.println("ready");
  //   Serial.print(bme.readTemperature());
  //Serial.println(" *C");
  //Serial.print(bme.readPressure() / 100.0F);
  time_2 = millis();
   Serial.println(czr.CO2() * 10.0);
  delay(5000);
  if (button.isPressed()) {
    display.clearDisplay();
    Serial.println(czr.CO2() * 10);
    display.setCursor(0, 20);
    display.setFont(&FreeMono9pt7b);  // Set a custom font
    display.setTextSize(0);  // Set text size. We are using a custom font so you should always use the text size of 0

    display.print("DOOT!");
    display.display();

    delay(500);
    unsigned long  co2[sampleNO] = {99.000, 99.000, 99.999, 99.888}; //clear the array

    //time_3= millis();
    //x[count]=((INTERVAL_MESSAGE*(count))/1000);// this is for the slope formula
    co2[0] = (czr.CO2() * 10.0);
    count = 1;

    val = 1;//button state
    delay(30);

   ;
    while (val = 1) {

      delay(100);
      display.clearDisplay();  // Clear the display so we can refresh
      display.setCursor(0, 20);
      display.print("CO2 PPM:");
      display.println( co2[count - 1]);
      display.print("sample #:");
      display.print(count - 1);
      display.display();  // Print everything we set previously
//************************************
      //things to do after 3 measurements
//************************************      
      if (count >= sampleNO) {
        val = 0;
        //PRINT THE READINGS AS THEY ARE TAKEN
        //Serial.print (co2[0]);
        //Serial.print (" ");
        // Serial.print (co2[1]);
        // Serial.print (" ");
        // Serial.print (co2[2]);
        // Serial.print (" ");
        // Serial.println (co2[3]);
        //THIS FUNCTION CONVERTS THE PPM TO UMOL CO2 AND GET'S A SLOPE
        FLUX(co2, sampleNO);

        display.clearDisplay();  // Clear the display so we can refresh
        display.setFont(&FreeMono9pt7b);  // Set a custom font
        display.setTextSize(0);  // Set text size. We are using a custom font so you should always use the text size of 0
        display.setCursor(0, 20);
        display.print("umol/m2/sec " );
        display.println(slope);
        display.print("r2= ");
        display.println(pow(r,2));
        display.display();  // Print everything we set previously
        delay(20000);
        display.clearDisplay();  // Clear the display so we can refresh        
        display.setCursor(0, 20);
        display.println("ppms " );
        display.print (co2[0]);
        display.print (" ");
         display.print (co2[1]);
         display.print (" ");
         display.print (co2[2]);
         display.print (" ");
         display.print (co2[3]);
        
        display.display(); 
         delay(20000);
        Serial.print (umol[0]);
        Serial.print (" ");
        Serial.print (umol[1]);
        Serial.print (" ");
        Serial.print (umol[2]);
       Serial.print (" ");
       Serial.println (umol[3]);
       Serial.print(slope);
       
        return;
      }
      else {
        //THIS TAKES 4 READINGS. ONCE WHEN THE BUTTON IS PUSHED, AND THREE MORE TIMES
        if (millis() >= time_2 + INTERVAL_MESSAGE ) {
          time_2 = millis();
          delay(50);
          //Serial.println(count);
         // Serial.println(millis());
          
          co2[count] = czr.CO2() * 10.0;
          count += 1;
          
        }
      }

    }
  }

}



// End of loop


//convert ppm to umols of co2
void FLUX(unsigned long gas[], int length ) {

  double ybar;

  double sy[sampleNO];

  double stdy;//Standard Deviation Y

  for (int n = 0; n < length; ++n) {
    //Serial.println((((gas[n]*1000000/1000000*chamberVol)*pr)/(293*0.08206)*1000000)/1000000);
    umol[n] = (((gas[n] * 1000000 / 1000000 * chamberVol) * pr) / (293 * 0.08206) * 1000000) / 1000000;
    ybar = (ybar + umol[n]);
  }

  for (int i = 0; i < sampleNO; i++) {



    sy[i] = pow(umol[i] - (ybar / length), 2.0);
    //sx[i]=pow((sx[i]-xbar),2);
    //stdx=stdx+sx[i];
    stdy = stdy + sy[i];

    //Serial.print("sy: ");
    //Serial.println(sy[i]);

   // Serial.println(xbar);
    //sy[i] ={xbar,xbar,xbar,xbar};
  }
  //outside the forloop
  stdy = sqrt(stdy / (sampleNO - 1));
  //Serial.print("stdvy: ");
  //Serial.println(stdy);
//one last fucking 4loop

  for (int j = 0; j < sampleNO; j++) {

    double zy[sampleNO];


    //zx[j]= (x[j]-xbar)/stdx;
    zy[j] = (umol[j] - (ybar / sampleNO)) / stdy;
    r = (zx[j] * zy[j]) + r;

    Serial.print("zx  ");
    Serial.println(zx[j]);
    //Serial.print("zy  ");
    //Serial.println(zy[j]);
    //Serial.print("r2= ");
    //Serial.println(r);
  }
  r = r / (length - 1);
  slope = ((stdy / stdx) * r) / (314.15 * 0.0001);//this is the flux
  //Serial.print("r2= ");
  //Serial.println(r);
  //Serial.print("flux umol/m2/sec= ");
  //Serial.println(slope);
  //Serial.print("ybar= ");
  //Serial.println(ybar/length);
  //Serial.print("xbar= ");
  //Serial.println(xbar);
}

//(((gas[n]/(chamberVol*1000000)*pr)/(293*0.08206))*1000000)
