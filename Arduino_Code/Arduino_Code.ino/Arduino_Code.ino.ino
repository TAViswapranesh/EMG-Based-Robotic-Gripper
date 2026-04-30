#define RATE 500
#define BAUD 115200
#define PIN A0
#define SIZE 128

int buf[SIZE];
int i = 0, s = 0;

int high = 25;
int low  = 10;

int st = 0;

void setup() {
  Serial.begin(BAUD);
}

void loop() {

  static unsigned long p = 0;
  unsigned long n = micros();
  unsigned long d = n - p;
  p = n;

  static long t = 0;
  t -= d;

  if (t < 0) {
    t += 1000000 / RATE;

    int val = analogRead(PIN);
    int sig = filt(val);
    int env = envlp(abs(sig));

    if (env > high) {
      st = 0;
    } 
    else if (env < low) {
      st = 1;
    }

    Serial.print(st);
    Serial.print(",");
    Serial.println(env);
  }
}

int envlp(int x){
  s -= buf[i];
  s += x;
  buf[i] = x;
  i = (i + 1) % SIZE;
  return (s / SIZE) * 2;
}

float filt(float in)
{
  float out = in;
  {
    static float a, b;
    float x = out - 0.05159732*a - 0.36347401*b;
    out = 0.01856301*x + 0.03712602*a + 0.01856301*b;
    b = a;
    a = x;
  }
  {
    static float a, b;
    float x = out + 0.53945795*a - 0.39764934*b;
    out = x - 2*a + b;
    b = a;
    a = x;
  }
  {
    static float a, b;
    float x = out - 0.47319594*a - 0.70744137*b;
    out = x + 2*a + b;
    b = a;
    a = x;
  }
  {
    static float a, b;
    float x = out + 1.00211112*a - 0.74520226*b;
    out = x - 2*a + b;
    b = a;
    a = x;
  }
  return out;
}