 
#include "Hash_V2.h"

Hash_V2 hashv2;
int degree[20];
int index = 0;
String content = "";
char character;

void setup() {
  Serial.begin(115200);
  Serial.println("GPIO test!");

hashv2.init_hash();
hashv2.initial_position();
//delay(5000);
//hashv2.say_hi(2,1000);
//hashv2.forward(5,1000);
//hashv2.turn_right(5,800);
//hashv2.turn_left(5,800);
//hashv2.move_right(5,800);
//hashv2.move_left(5,800);
//hashv2.ball_kick_right(1,1000);
//hashv2.ball_kick_left(1,1000);
//hashv2.max_sit(1, 2000);
//hashv2.bow(1,2000);
//hashv2.right_bow(1,2000);
//hashv2.left_bow(1,2000);
//hashv2.ape_move(3,2000);
//hashv2.push_up(3,3000);
//hashv2.clap(3,2000);
//hashv2.right_leg_up(3, 2000);
//hashv2.left_leg_up(3, 2000);
//hashv2.hip_pose(1, 2000);
//hashv2.right_leg_balance(1, 3000);
//hashv2.left_leg_balance(1, 3000);
//hashv2.flying_action(3, 2000);
//hashv2.hand_sit_zigzak(3, 2000);

}

void loop() {


}
void serialEvent() {
  //Sample serial input: "90,150,150,30,90,90,90,30,30,150,90,90,30,30,30,150,150,150,90,90,"
  String degree;
  degree = Serial.readString();
  //Serial.println(degree);
  executeAngle(degree);
}

void executeAngle(String degree) {
  int angle_array[20], r = 0, t = 0;
  //Serial.println(degree);
  for (int i = 0; i < degree.length(); i++)
  {
    if (degree.charAt(i) == ',')
    {
      angle_array[t] = degree.substring(r, i).toInt();
      r = (i + 1);
      t++;
    }
  }
  for (int i = 0; i < 20; i++) {
    Serial.print(angle_array[i]);
    Serial.print("|");
  }
  Serial.println("");
  hashv2.move_servo(2000, angle_array);
}
