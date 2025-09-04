#include <rcj_robot.h>
RCJ_Robot r;
int cnt_aim = 0;
int cnt_ball_in_kick = 0;
int target;
int shift = 60;
bool arrived_to_goal = false;
int ba;
int bd;
int xb;
int yb;
int v;
#define Look_At_Goal false
void setup() {
  r.robot1_x = 155;
  r.robot1_y = 107;
  r.GY_SENS = 100;
  r.init();
  r.buzzer(1);
  delay(100);
  r.buzzer(0);
}

void loop() {
  update();
  if (!r.DIP1) {
    if (r.Ball_In_Kicker) {
      goal();
    } else if (r.is_ball) {
      cnt_ball_in_kick = 0;
      r.reverse_GY = false;
      r.spin(1);
      r.speed = 10;
      move(xb * r.speed, yb * r.speed, ba * r.speed);
      if (xb < 20 && xb > -20 && yb > 30 && yb < 55) {
        int xb_ = xb, yb_ = yb, ba_ = ba, cnt = 0;
        while (!r.Ball_In_Kicker && cnt < 30) {
          update();
          move(xb_ * r.speed, yb_ * r.speed, ba_ * r.speed * 0.3);
          cnt++;
        }
      }
    } else {
      r.reverse_GY = false;
      r.spin(false);
      move(0, 0, 0);
    }
  } else {
    r.reverse_GY = false;
    r.spin(false);
    r.stop();
  }
}

void move(float Vx, float Vy, float w) {
  r.use_GY = false;
  int Vl1 = 32.76608177 * Vx + 22.94305745 * Vy + 12.0 * w;
  int Vl2 = -32.76608177 * Vx + 22.94305745 * Vy + 12.0 * w;
  int Vr2 = -32.76608177 * Vx - 22.94305745 * Vy + 12.0 * w;
  int Vr1 = 32.76608177 * Vx - 22.94305745 * Vy + 12.0 * w;
  r.motor(Vl1, Vl2, Vr2, Vr1);
  r.use_GY = true;
}

void goal() {
  r.reverse_GY = true;
  r.spin(1);
  r.stop();
  if (!r.DIP2) {
    r.reverse_GY = false;
    r.speed = 60000;
    r.moveAngle(0);
    r.shoot();
  } else {
    r.speed = 15000;
    // r.GY_SENS = 50;
    if (cnt_ball_in_kick < 10) {
      r.reverse_GY = false;
      r.moveAngle(0);
      cnt_ball_in_kick += 1;
      cnt_aim = 0;
      arrived_to_goal = false;
    } else if (!r.is_yellow) {
      if (r.GY > 45 || r.GY < -45) r.stop();
      else r.moveAngle(180);
    } else if (r.distance_yellow < 90 && !arrived_to_goal) {
      cnt_aim = 0;
      r.moveAngle(r.yellow_angle + 180);
    } else if (r.distance_yellow > 105 && !arrived_to_goal) {
      cnt_aim = 0;
      r.moveAngle(r.yellow_angle);
    } else {
      arrived_to_goal = true;
      if (r.lookToward(r.yellow_angle)) {
        if (cnt_aim < 3) r.stop();
        else r.shoot();
        cnt_aim += 1;
      }
    }
  }
}

void update() {
  r.readSensors();
  r.readInputs();
  r.read_GY();
  r.read_MV();
  r.printCam();


  if (r.SW2) r.set_GY();
  if (r.SW1) r.shoot();
  ba = r.ball_angle;
  if (ba > 180) ba -= 360;
  bd = r.distance_ball;
  xb = r.ball_x - r.robot1_x;
  yb = r.ball_y - r.robot1_y;
  v = 400;
  r.GY_SENS = 100;


  // r.display.clearDisplay();
  // r.display.setTextSize(2);
  // r.display.setCursor(0, 0);
  // r.display.print("dy:");
  // r.display.println(r.distance_yellow);
  // r.display.print("xb:");
  // r.display.println(xb);
  // r.display.print("yb:");
  // r.display.println(yb);
  // r.display.display();
}