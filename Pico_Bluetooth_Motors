#include <SerialBT.h>

#ifndef LED_BUILTIN
#define LED_BUILTIN 25
#endif

int led_pin = LED_BUILTIN;
int servo_pins[4] = {2, 3, 4, 5};
int dead_band_deg = 2;
char *name_bt = (char *)"PICO2W_SPP";

int pwm_freq = 50;
int pwm_range = 20000;
int pulse_min_us = 500;
int pulse_max_us = 2500;

int last_angle[4] = {90, 90, 90, 90};
String bt_line = "";
int last_seen = 0;
int last_blink = 0;
int led_state = 0;

void handle_line(String line);
void write_with_deadband(int index, int target);
int clamp(int target);
int needs_move(int target, int prev);
int is_alive(void);
int angle_to_pulse(int angle);
int clamp_pwm(int us);

void setup()
{
  pinMode(led_pin, OUTPUT);
  digitalWrite(led_pin, LOW);

  Serial.begin(115200);
  if (Serial == false)
  {
    delay(10);
  }

  analogWriteFreq(pwm_freq);
  analogWriteRange(pwm_range);

  for (int i = 0; i < 4; i++)
  {
    pinMode(servo_pins[i], OUTPUT);
    analogWrite(servo_pins[i], 1500);
  }

  SerialBT.setName(name_bt);
  SerialBT.begin();
}

void loop()
{
  while (SerialBT.available() == true)
  {
    char c = (char)SerialBT.read();

    if (c == '\n')
    {
      String line = bt_line;
      bt_line = "";
      handle_line(line);
    }
    else if (c != '\r')
    {
      if (bt_line.length() < 255)
      {
        bt_line += c;
      }
    }
  }

  int period;
  if ((millis() - last_seen) <= 1200)
  {
    period = 150;
  }
  else
  {
    period = 700;
  }

  if (millis() - last_blink > period)
  {
    led_state = 1 - led_state;
    if (led_state == 1)
    {
      digitalWrite(led_pin, HIGH);
    }
    else
    {
      digitalWrite(led_pin, LOW);
    }
    last_blink = millis();
  }
}

void handle_line(String line)
{
  line.trim();
  if (line.length() == 0)
  {
    return;
  }

  last_seen = millis();

  if (line.startsWith("ANG:") == false)
  {
    return;
  }

  int ang[4] = {last_angle[0], last_angle[1], last_angle[2], last_angle[3]};
  int index = 0;
  int start_index = 4;

  for (int i = 4; i <= line.length(); i++)
  {
    if (i == line.length() || line[i] == ',')
    {
      if (index < 4)
      {
        int val = line.substring(start_index, i).toInt();
        ang[index] = val;
        index = index + 1;
      }
      start_index = i + 1;
    }
  }

  if (index != 4)
  {
    return;
  }

  for (int i = 0; i < 4; i++)
  {
    write_with_deadband(i, ang[i]);
  }
}

void write_with_deadband(int index, int target)
{
  target = clamp(target);
  if (needs_move(target, last_angle[index]) == true)
  {
    int pulse = angle_to_pulse(target);
    pulse = clamp_pwm(pulse);
    analogWrite(servo_pins[index], pulse);
    last_angle[index] = target;
  }
}

int clamp(int target)
{
  if (target < 0)
  {
    return 0;
  }
  else if (target > 180)
  {
    return 180;
  }
  else
  {
    return target;
  }
}

int needs_move(int target, int prev)
{
  if (abs(target - prev) >= dead_band_deg)
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

int is_alive(void)
{
  int time_difference = millis() - last_seen;
  if (time_difference <= 1200)
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

int angle_to_pulse(int angle)
{
  angle = clamp(angle);
  return map(angle, 0, 180, pulse_min_us, pulse_max_us);
}

int clamp_pwm(int us)
{
  if (us < 0)
  {
    return 0;
  }
  else if (us > pwm_range)
  {
    return pwm_range;
  }
  else
  {
    return us;
  }
}
