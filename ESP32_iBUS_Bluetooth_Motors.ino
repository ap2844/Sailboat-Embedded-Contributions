#include <HardwareSerial.h>
#include <BluetoothSerial.h>

#ifndef CONFIG_BT_ENABLED 
#define CONFIG_BT_ENABLED
#endif

#ifndef CONFIG_BLUEDROID_ENABLED
#define CONFIG_BLUEDROID_ENABLED
#endif

HardwareSerial IBUS(2);
int PIN_RX2 = 16;
int PIN_TX2 = 17;
int baud = 115200;

int IBUS_LEN = 0x20;
int IBUS_CMD = 0x40;
int const IBUS_CHN = 14;

BluetoothSerial SerialBT;
int PICO_MAC[6] = {0x2C, 0xCF, 0x67, 0xD1, 0xE3, 0x46};

int send_period = 50;
int backoff = 1000;

int buffer[34];
int ch[IBUS_CHN];

int a0 = 90, a1 = 90, a2 = 90, a3 = 90;

int last_transmission = 0;
int next_retry = 0;

int clamp_value(int value, int low, int high);
int map_angle(int value);
int read_16_bytes(int *buffer, int index);
bool read_ibus_frame(void);

void setup()
{
  Serial.begin(115200);
  IBUS.begin(baud, SERIAL_8N1, PIN_RX2, PIN_TX2);
  SerialBT.begin("ESP32_SPP_CLIENT", true);
}

void loop()
{
  int now = millis();

  if (read_ibus_frame() == true)
  {
    a0 = map_angle(ch[0]);
    a1 = map_angle(ch[1]);
    a2 = 180 - map_angle(ch[2]);
    a3 = map_angle(ch[3]);
  }

  if (SerialBT.connected() == false && now >= next_retry)
  {
    bool ok = SerialBT.connect((uint8_t *)PICO_MAC);
    next_retry = millis() + backoff;

    if (ok == false)
    {
      backoff = min(backoff * 2, 5000);
    }
    else
    {
      backoff = 1000;
    }
  }

  if (millis() - last_transmission >= send_period)
  {
    if (SerialBT.connected() == true)
    {
      SerialBT.printf("ANG:%i,%i,%i,%i\n", a0, a1, a2, a3);
    }

    last_transmission = millis();
  }

  delay(3);
}

int clamp_value(int value, int low, int high)
{
  if (value < low)
  {
    return low;
  }
  else if (value > high)
  {
    return high;
  }
  else
  {
    return value;
  }
}

int map_angle(int value)
{
  value = clamp_value(value, 1000, 2000);
  int angle = map(value, 1000, 2000, 0, 180);
  return angle;
}

int read_16_bytes(int *buffer, int index)
{
  int buffer_low = (buffer[index] & 0xFF);
  int buffer_high = ((buffer[index + 1] & 0xFF) << 8);
  int combined_value = buffer_low | buffer_high;
  return combined_value;
}

bool read_ibus_frame()
{
  while (IBUS.available())
  {
    if (IBUS.peek() != IBUS_LEN)
    {
      IBUS.read();
      continue;
    }

    if (IBUS.available() < 32)
    {
      return false;
    }

    for (int i = 0; i < 32; i++)
    {
      buffer[i] = IBUS.read();
    }

    if (buffer[0] != IBUS_LEN || buffer[1] != IBUS_CMD)
    {
      continue;
    }

    int sum = 0;
    for (int i = 0; i < 30; i++)
    {
      sum += (buffer[i] & 0xFF);
    }

    int expected = 0xFFFF - (sum & 0xFFFF);
    int got = read_16_bytes(buffer, 30);

    if (expected != got)
    {
      continue;
    }

    for (int i = 0; i < IBUS_CHN; i++)
    {
      ch[i] = read_16_bytes(buffer, 2 + 2 * i);
    }

    return true;
  }

  return false;
}
