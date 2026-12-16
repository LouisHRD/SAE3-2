char key_value = '\0';
char key_flag = '\0';
volatile bool key_triggered = false;
unsigned long key_mode_time = 0;

void keyValue()
{
  if (millis() - key_mode_time > 500)
  {
    key_mode_time = millis();
    key_triggered = true;
  }
}

bool getKeyValue()
{
  if (key_triggered)
  {
    key_triggered = false;
    key_value = '1';
    return true;
  }
  return false;
}

void keyInit()
{
  pinMode(KEY_MODE, INPUT_PULLUP);
  attachPinChangeInterrupt(KEY_MODE, keyValue, FALLING);
}
