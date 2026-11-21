#include <Servo.h>

const int ANGLE_ENC_SW = 2; // encoder switch
const int ANGLE_ENC_DT = 4; // encoder DT pin. turns on specifically if the encoder is turned counterclockwise
const int ANGLE_ENC_CLK = 6; // encoder clock. turns on when the encoder is turned

// TODO fan pin constants

int angle_enc_clk_curr; // state of encoder clock now
int angle_enc_clk_prev; // previous encoder clock state
int motor_speed;

Servo servo;
const int SERVO_PIN = 8;
int servoAngle = 0;

void setup() {
  pinMode(ANGLE_ENC_SW,INPUT);
  pinMode(ANGLE_ENC_DT,INPUT);
  pinMode(ANGLE_ENC_CLK,INPUT);

  // TODO pin modesetting as necessary

  angle_enc_clk_prev = digitalRead(ANGLE_ENC_CLK);
//  fan_enc_clk_prev = digitalRead(FAN_ENC_CLK);

  servo.attach(SERVO_PIN);
  servo.write(0);

  Serial.begin(9600);
}

inline void angleAdjust() {
  // angle control subroutine
  angle_enc_clk_curr = digitalRead(ANGLE_ENC_CLK);
  
  if(angle_enc_clk_curr == HIGH && angle_enc_clk_prev == LOW) { // encoder turned
    if(digitalRead(ANGLE_ENC_DT) == HIGH) { // counterclockwise
      // servo.write(++servoAngle);
      Serial.println("angle incr");
    } else { // clockwise
      // servo.write(--servoAngle);
      Serial.println("angle decr");
    }
  }
  
  angle_enc_clk_prev = angle_enc_clk_curr;
}

//inline void speedAdjust() {
//  // fan speed control subroutine
//  fan_enc_clk_curr = digitalRead(FAN_ENC_CLK);
//  
//  if(fan_enc_clk_curr == HIGH && fan_enc_clk_prev == LOW) { // encoder turned
//    if(digitalRead(FAN_ENC_DT) == HIGH) { // counterclockwise
//      motor_speed--;
//    } else { // clockwise
//      motor_speed++;
//    }
//  }
//  
//  fan_enc_clk_prev = fan_enc_clk_curr;
//}

void loop() {

  angleAdjust();
//  speedAdjust();

  delay(15);
}
