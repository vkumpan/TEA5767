// This demo application illustrates the functionality of the TEA5767 driver.
// It demonstrates how to:
//   - Search for stations (both up and down).
//   - Retrieve and display information about the currently tuned station.
//   - Manually set a station by frequency.
//   - Enable and disable mute.
//   - Enter and exit standby mode.
#include <Wire.h>
#include <TEA5767.h>

// Optional: this callback function can be passed to the TEA5767 constructor.
// It is invoked whenever the radio state is updated.
// You can use it to display the current information on an external
// module (e.g., OLED/LCD) or simply log it to the Serial monitor
// for debugging, as shown here.
void radioPrintInfo(const tea5767_info_t *info);

// Optional: this callback function can be passed to the TEA5767 constructor.
// You can override only the settings you care about here, leaving
// all other values at their defaults. For example, you might want
// to change the band limits, mute setting, or de-emphasis time.
// This way, you avoid having to manually initialize every property.
void radioUpdateConfig(tea5767_config_t *config);

TEA5767 radio(&radioPrintInfo, &radioUpdateConfig);
float foundStations[10];
int stationCount;

void setup() {
  Serial.begin(9600);
  Wire.begin();
}

void loop() {
  stationCount = 0;
  radio.awake();
  for (int i = 0; i < 10; i++) {
    radio.searchUp();
    tea5767_info_t info;
    radio.getInfo(&info);
    if (info.band_limit_reached) {
      break;
    }
    foundStations[stationCount] = info.mhz;
    stationCount++;
    delay(5000);
  }

  int idx = random(0, stationCount);
  radio.setFrequency(foundStations[idx]);
  delay(3000);

  radio.mute();
  delay(3000);

  idx = random(0, stationCount);
  radio.setFrequency(foundStations[idx]);
  delay(3000);

  radio.unmute();
  delay(5000);

  for (int i = 0; i < 10; i++) {
    radio.mute();
    radio.searchDown();
    tea5767_info_t info;
    radio.getInfo(&info);
    if (info.band_limit_reached) {
      radio.unmute();
      break;
    }
    radio.unmute();
    delay(5000);
  }

  radio.standby();
  delay(5000);
}

void radioPrintInfo(const tea5767_info_t *info) {
  Serial.println("**********");
  if (info->muted) {
    Serial.println("Muted!");
  } else if (info->standby) {
    Serial.println("Standby!");
  } else {
    if (info->searching) {
      Serial.println("Searching...");
    } else {
      Serial.print(info->mhz);
      Serial.println("MHz");
    }
  }
  Serial.print("Stereo: ");
  Serial.println(info->stereo ? "Stereo" : "Mono");
  Serial.print("Tune: ");
  Serial.println(info->tune);
  Serial.print("Signal level: ");
  Serial.print(info->signal_level);
  Serial.println("%");
  Serial.println("**********");
}

void radioUpdateConfig(tea5767_config_t *config) {
  config->standby = false;
}
