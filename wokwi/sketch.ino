const int pwmPins[4] = {PA8, PA6, PA7, PB0};
const int dirPins[4] = {PB12, PB13, PB14, PB15};
float rpm[4] = {0}, integral[4] = {0}, target[4] = {0};
int centerV, centerH, count = 0;
int axis(int value, int center) {
  if (value > center + 100) return 1;
  if (value < center - 100) return -1;
  return 0;
}
void setup() {
  Serial.begin(115200);
  analogReadResolution(10);
  analogWriteResolution(8);
  for (int i = 0; i < 4; i++) {
    pinMode(pwmPins[i], OUTPUT);
    pinMode(dirPins[i], OUTPUT);
  }
  delay(200);
  centerV = analogRead(PA1);
  centerH = analogRead(PA2);
  Serial.println("ROBOMINI Chassis Ready - Simulated feedback");
}
void loop() {
  float speed = analogRead(PA0) * 100.0f / 1023.0f;
  int vert = analogRead(PA1), horz = analogRead(PA2);
  float vx = axis(vert, centerV) * speed;
  float vy = axis(horz, centerH) * speed; // positive left
  target[0] = vx - vy; target[1] = vx + vy;
  target[2] = vx + vy; target[3] = vx - vy;
  float peak = 0;
  for (int i=0;i<4;i++) peak = max(peak, fabsf(target[i]));
  if (peak > speed && speed > 0) for (int i=0;i<4;i++) target[i] *= speed/peak;
  for(int i=0;i<4;i++) {
    float error=target[i]-rpm[i];
    integral[i]=constrain(integral[i]+error*0.02f,-12.5f,12.5f);
    float u=constrain(0.025f*error+0.08f*integral[i],-1.0f,1.0f);
    if(target[i]==0){u=0;integral[i]=0;}
    digitalWrite(dirPins[i],u>=0?HIGH:LOW);
    analogWrite(pwmPins[i],int(fabsf(u)*255));
    rpm[i]+=(u*110.0f-rpm[i])*0.02f/0.3f;
  }
  if(++count>=10){
    count=0;
    const char* labels[]={"FL:"," FR:"," RL:"," RR:"};
    for(int i=0;i<4;i++){Serial.print(labels[i]);Serial.print(rpm[i],1);}
    Serial.print(" V:");Serial.print(vert);
    Serial.print(" H:");Serial.print(horz);
    Serial.print(" Speed:");Serial.println(speed);
  }
  delay(20);
}
