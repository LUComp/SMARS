const int TRIG_PIN = 9;
const int ECHO_PIN = 10;

const int OBSTACLE_THRESHOLD = 10; 

void setup() {
  pinMode(TRIG_PIN, OUTPUT); 
  pinMode(ECHO_PIN, INPUT);  
  Serial.begin(9600);        
}

void loop() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  long duration = pulseIn(ECHO_PIN, HIGH);
  

  int distanceCm = duration * 0.034 / 2;

  //  BOOLEAN  LOGIC 
  
  bool shouldStop = false;
  bool shouldMove = true;

  // Check if a physical object is detected 
  Serial.println(distanceCm);

  if (distanceCm > 0 && distanceCm < OBSTACLE_THRESHOLD) {
    return false;
  };

  return true;

}

