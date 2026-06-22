
//////////////////////////////////////////////
//        RemoteXY include library          //
//////////////////////////////////////////////

// RemoteXY select connection mode and include library
#define REMOTEXY_MODE__ESP8266_HARDSERIAL_POINT

// RemoteXY connection settings
#define REMOTEXY_SERIAL Serial
#define REMOTEXY_SERIAL_SPEED 115200
#define REMOTEXY_WIFI_SSID "Fan_Controller"
#define REMOTEXY_WIFI_PASSWORD "12345678"
#define REMOTEXY_SERVER_PORT 6377
#define REMOTEXY_ACCESS_PASSWORD "12345678"

#include <RemoteXY.h>
#include <Bonezegei_DHT11.h>

// RemoteXY GUI configuration  
#pragma pack(push, 1)  
uint8_t const PROGMEM RemoteXY_CONF_PROGMEM[] =   // 157 bytes V19 
  { 255,1,0,10,0,150,0,19,0,0,0,70,97,110,95,67,111,110,116,114,
  111,108,108,101,114,0,4,2,106,200,200,84,1,1,5,0,72,37,32,30,
  30,63,32,10,10,4,166,140,2,26,0,0,0,0,0,0,200,66,0,0,
  0,0,2,29,110,44,22,72,9,83,9,0,2,26,31,31,79,78,0,79,
  70,70,0,67,31,61,40,10,63,42,75,4,78,2,26,2,74,26,96,49,
  9,64,3,75,4,9,2,4,16,64,70,97,110,32,67,111,110,116,114,111,
  108,108,101,114,0,74,18,19,71,9,57,6,92,4,9,2,4,16,64,84,
  101,109,112,101,114,97,116,117,114,101,32,86,97,108,117,101,0 };
  
// This structure defines all the variables and events of your control interface 
struct {
    // input variables
  uint8_t switch_01;        // Fan switch: =1 if ON, =0 if OFF
  
    // output variables
  float circularBar_01;     // Circular bar display (0-100)
  float value_01;           // Temperature value display
  uint8_t strings_01;       // Fan status string (0-1)
  uint8_t strings_03;       // Temperature status string (0-1)
  
    // other variable
  uint8_t connect_flag;     // =1 if connected, else =0
} RemoteXY;   
#pragma pack(pop)

/////////////////////////////////////////////
//           Pin definitions               //
/////////////////////////////////////////////

#define PIN_SWITCH_01 4       // Fan control pin
#define DHT_PIN 3             // DHT11 sensor pin

// DHT11 sensor object
Bonezegei_DHT11 dht(DHT_PIN);

// Timing variables
unsigned long lastDHTRead = 0;
const unsigned long DHT_READ_INTERVAL = 3000;  // Read DHT every 3 seconds

// Temperature thresholds
const float TEMP_HIGH_THRESHOLD = 30.0;  // Temperature warning threshold (°C)

void setup() 
{
  RemoteXY_Init();
  
  pinMode(PIN_SWITCH_01, OUTPUT);
  
  // Initialize DHT11 sensor
  dht.begin();
  
  // Initialize RemoteXY display values
  RemoteXY.circularBar_01 = 0;
  RemoteXY.value_01 = 0;
  RemoteXY.strings_01 = 0;  // Fan status: 0=OFF
  RemoteXY.strings_03 = 0;  // Temperature status: 0=Normal
}

void loop() 
{ 
  RemoteXYEngine.handler();
  
  // Control fan based on switch state
  digitalWrite(PIN_SWITCH_01, (RemoteXY.switch_01 == 0) ? LOW : HIGH);
  
  // Update fan status string
  RemoteXY.strings_01 = RemoteXY.switch_01;  // 0=OFF, 1=ON
  
  // Read DHT11 sensor at intervals (non-blocking)
  unsigned long currentMillis = millis();
  if (currentMillis - lastDHTRead >= DHT_READ_INTERVAL) {
    lastDHTRead = currentMillis;
    
    if (dht.getData()) {
      float temperature = dht.getTemperature();
      float humidity = dht.getHumidity();
      
      // Update temperature displays
      RemoteXY.circularBar_01 = constrain(temperature, 0, 100);  // Circular bar (0-100°C)
      RemoteXY.value_01 = temperature;  // Exact temperature value
      
      // Update temperature status string
      // 0 = Normal (< 30°C), 1 = High (>= 30°C)
      RemoteXY.strings_03 = (temperature >= TEMP_HIGH_THRESHOLD) ? 1 : 0;
      
      // Optional: You could add automatic fan control based on temperature
      // Uncomment the following lines to enable auto-control:
      /*
      if (temperature >= TEMP_HIGH_THRESHOLD) {
        RemoteXY.switch_01 = 1;  // Turn fan ON automatically
        digitalWrite(PIN_SWITCH_01, HIGH);
      }
      */
    }
    else {
      // If sensor read fails, indicate error
      RemoteXY.circularBar_01 = 0;
      RemoteXY.value_01 = 0;
      RemoteXY.strings_03 = 0;
    }
  }
  
  // Don't use delay() - RemoteXY needs continuous execution
}