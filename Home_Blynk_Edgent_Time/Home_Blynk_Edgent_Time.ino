
// Fill-in information from your Blynk Template here
#define BLYNK_TEMPLATE_ID "TMPLvySNuPgl"
#define BLYNK_DEVICE_NAME "Home NodeMCU"

#define BLYNK_FIRMWARE_VERSION        "0.1.0"

#define BLYNK_PRINT Serial
//#define BLYNK_DEBUG

#define APP_DEBUG

// Uncomment your board, or configure a custom board in Settings.h
//#define USE_SPARKFUN_BLYNK_BOARD
#define USE_NODE_MCU_BOARD
//#define USE_WITTY_CLOUD_BOARD
//#define USE_WEMOS_D1_MINI

#include "BlynkEdgent.h"
#include <ezTime.h>

Timezone local;
BlynkTimer timer;

//D3 not working in new app
//D8 not working
//Rx,Tx pin are used (D9, D10)
byte pins[8] = {D0, D1, D2, D5, D6, D7, D9, D10};
byte virtualPins[8] = {V0, V1, V2, V3, V4, V5, V6, V7};
int relayOnHour;
int relayOnMinute;
int relayOffHour;
int relayOffMinute;
int hours;
int minutes;
boolean upadetHour = false;

BLYNK_CONNECTED() {
  Blynk.sendInternal("utc", "time");      // Unix timestamp (with msecs)
  Blynk.sendInternal("utc", "tz_rule");   // POSIX TZ rule
  Blynk.syncVirtual(V0, V1, V2, V3, V4, V5, V6, V7, V8, V9,V10);
}

BLYNK_WRITE(InternalPinUTC) {
  String cmd = param[0].asStr();
  if (cmd == "time") {
    const uint64_t utc_time = param[1].asLongLong();
    UTC.setTime(utc_time / 1000, utc_time % 1000);
    Serial.print("Unix time (UTC): "); Serial.println(utc_time);
  } else if (cmd == "tz_rule") {
    String tz_rule = param[1].asStr();
    local.setPosix(tz_rule);
    Serial.print("POSIX TZ rule:   "); Serial.println(tz_rule);
  }
}

void setup()
{
  //  Serial.begin(9600);
  delay(100);

  BlynkEdgent.begin();
  delay(100);

  for (int i = 0; i < sizeof(pins) / sizeof(byte); i++ ) {
    pinMode(pins[i], OUTPUT);
    digitalWrite(pins[i], HIGH);
    delay(10);
  }
  timer.setInterval( 20 * 1000L, clockDis);
}

BLYNK_WRITE(V0) {
  int pinData = param.asInt();
  if (pinData == 1) {
    digitalWrite(pins[0], LOW);
  }
  else if (pinData == 0) {
    digitalWrite(pins[0], HIGH);
  }

  //    Serial.println(pinData);
}
BLYNK_WRITE(V1) {
  int pinData = param.asInt();
  if (pinData == 1) {
    digitalWrite(pins[1], LOW);
  }
  else if (pinData == 0) {
    digitalWrite(pins[1], HIGH);
  }
}
BLYNK_WRITE(V2) {
  int pinData = param.asInt();
  if (pinData == 1) {
    digitalWrite(pins[2], LOW);
  }
  else if (pinData == 0) {
    digitalWrite(pins[2], HIGH);
  }
}
BLYNK_WRITE(V3) {
  int pinData = param.asInt();
  if (pinData == 1) {
    digitalWrite(pins[3], LOW);
  }
  else if (pinData == 0) {
    digitalWrite(pins[3], HIGH);
  }
}

BLYNK_WRITE(V4) {
  int pinData = param.asInt();
  if (pinData == 1) {
    digitalWrite(pins[4], LOW);
  }
  else if (pinData == 0) {
    digitalWrite(pins[4], HIGH);
  }
}

BLYNK_WRITE(V5) {
  int pinData = param.asInt();
  if (pinData == 1) {
    digitalWrite(pins[5], LOW);
  }
  else if (pinData == 0) {
    digitalWrite(pins[5], HIGH);
  }
}
BLYNK_WRITE(V6) {
  int pinData = param.asInt();
  if (pinData == 1) {
    digitalWrite(pins[6], LOW);
  }
  else if (pinData == 0) {
    digitalWrite(pins[6], HIGH);
  }
}
BLYNK_WRITE(V7) {
  int pinData = param.asInt();
  if (pinData == 1) {
    digitalWrite(pins[7], LOW);
  }
  else if (pinData == 0) {
    digitalWrite(pins[7], HIGH);
  }
}

BLYNK_WRITE(V8) {
  relayOffHour = param.asInt();
  //    Serial.println(relayMinute);
}
BLYNK_WRITE(V9) {
  relayOffMinute = param.asInt();
  //      Serial.println(relayOffMinute);
}
BLYNK_WRITE(V10) {
  int data = param.asInt();
  //Serial.println(data);
  if (data == 1) {

    for (int i = 0; i < sizeof(pins) / sizeof(byte); i++ ) {
      Blynk.virtualWrite(virtualPins[i], LOW);
      if ( digitalRead(pins[i]) == LOW ) digitalWrite(pins[i], HIGH);
      delay(200);
    }
     Blynk.virtualWrite(V10, LOW);
  }
}


void loop() {
  BlynkEdgent.run();
  timer.run();
}

int getMinuteGap(int relaySetMinutePara ) {

  int minGap = minutes - relaySetMinutePara;

  if (minGap >= 0) {
    upadetHour = false;
  }

  else {
    upadetHour = true;
    minGap = minGap + 60;
  }
  return minGap;
}

void clockDis() {

  String getTimeInStr = local.dateTime("H:i");
  hours = getTimeInStr.substring(0, 2).toInt();
  minutes = getTimeInStr.substring(3).toInt();

  //  setRelayTime(1, relayOnHour, relayOnMinute);
  //  delay(1000);
  setRelayTime(0, relayOffHour, relayOffMinute);
  delay(1000);
}

void setRelayTime(boolean relayState, int relayHour, int relayMinute) {

  int minuteGap = getMinuteGap(relayMinute);

  if (upadetHour == true) {
    relayHour++;
    if (relayHour == 24) {
      relayHour = 0;
    }
  }
  else {
    relayHour = relayHour;
  }

  if (hours == relayHour && minuteGap == 0 ) {
    if ( digitalRead(pins[0]) == relayState ) {
      digitalWrite(pins[0], !relayState);
      Blynk.virtualWrite(V0, relayState);
    }
  }

  else if (hours == relayHour && minuteGap == 1 ) {
    if ( digitalRead(pins[1]) == relayState ) {
      digitalWrite(pins[1], !relayState);
      Blynk.virtualWrite(V1, relayState);
    }
  }
  
  else if (hours == relayHour && minuteGap == 2 ) {
    if ( digitalRead(pins[2]) == relayState ) {
      digitalWrite(pins[2], !relayState);
      Blynk.virtualWrite(V2, relayState);
    }
  }
 
  else if (hours == relayHour && minuteGap == 3 ) {
    if ( digitalRead(pins[3]) == relayState ) {
      digitalWrite(pins[3], !relayState);
      Blynk.virtualWrite(V3, relayState);
    }
  }
  
  else if (hours == relayHour && minuteGap == 4 ) {
    if ( digitalRead(pins[4]) == relayState ) {
      digitalWrite(pins[4], !relayState);
      Blynk.virtualWrite(V4, relayState);
    }
  }
 
  else if (hours == relayHour && minuteGap == 5 ) {
    if ( digitalRead(pins[5]) == relayState ) {
      digitalWrite(pins[5], !relayState);
      Blynk.virtualWrite(V5, relayState);
    }
  }
  
  else if (hours == relayHour && minuteGap == 6 ) {
    if ( digitalRead(pins[6]) == relayState ) {
      digitalWrite(pins[6], !relayState);
      Blynk.virtualWrite(V6, relayState);
    }
  }

   else if (hours == relayHour && minuteGap == 7 ) {
    if ( digitalRead(pins[7]) == relayState ) {
      digitalWrite(pins[7], !relayState);
      Blynk.virtualWrite(V7, relayState);
    }
  }

}
