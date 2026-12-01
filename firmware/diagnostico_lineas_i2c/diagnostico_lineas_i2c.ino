// Diagnostico: lee el nivel de SDA(21) y SCL(22) con y sin pull-up interno.
void setup(){ Serial.begin(115200); delay(500); Serial.println("INICIO lineas"); }
void loop(){
  pinMode(21, INPUT); pinMode(22, INPUT); delay(20);
  int sdaF=digitalRead(21), sclF=digitalRead(22);
  pinMode(21, INPUT_PULLUP); pinMode(22, INPUT_PULLUP); delay(20);
  int sdaP=digitalRead(21), sclP=digitalRead(22);
  pinMode(21, INPUT_PULLDOWN); pinMode(22, INPUT_PULLDOWN); delay(20);
  int sdaD=digitalRead(21), sclD=digitalRead(22);
  Serial.printf("SDA: libre=%d pullup=%d pulldown=%d | SCL: libre=%d pullup=%d pulldown=%d\n",sdaF,sdaP,sdaD,sclF,sclP,sclD);
  delay(500);
}
