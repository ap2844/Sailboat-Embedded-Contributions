#include <BluetoothSerial.h>

#ifndef CONFIG_BT_ENABLED
#define CONFIG_BT_ENABLED
#endif

#ifndef CONFIG_BLUEDROID_ENABLED
#define CONFIG_BLUEDROID_ENABLED
#endif

BluetoothSerial SerialBT;

int pot_pins[4] = {32, 33, 34, 35};

int send_period = 50;
int last_transmission = 0;

int alpha_percentage = 30;
int filter[4] = {90, 90, 90, 90};

int PICO_MAC[6] = {0x2C, 0xCF, 0x67, 0xD1, 0xE3, 0x46};

int map_angle_from_adc(int raw)
{
  if (raw < 0) raw = 0;
  else if (raw > 4095) raw = 4095;
  return map(raw, 0, 4095, 0, 180);
}

int linear_interpolate(int a, int b, int percentage)
{
  return a + ((b - a) * percentage) / 100;
}

void setup()
{
  Serial.begin(115200);
  for (int i = 0; i < 4; i++) pinMode(pot_pins[i], INPUT);

  SerialBT.begin("ESP32_SPP_CLIENT", true);
}

void loop()
{
  int ang[4];

  for (int i = 0; i < 4; i++)
  {
    int raw = analogRead(pot_pins[i]);
    int value = map_angle_from_adc(raw);
    filter[i] = linear_interpolate(filter[i], value, alpha_percentage);
    ang[i] = filter[i];
  }

  if (SerialBT.connected() == false)
  {
    SerialBT.connect((uint8_t *)PICO_MAC);
  }

  if (millis() - last_transmission >= send_period)
  {
    if (SerialBT.connected() == true)
    {
      SerialBT.printf("ANG:%i,%i,%i,%i\n", ang[0], ang[1], ang[2], ang[3]);
      Serial.printf("TX ANG (pots): %d,%d,%d,%d\n", ang[0], ang[1], ang[2], ang[3]);
    }
    last_transmission = millis();
  }

  delay(3);
}
