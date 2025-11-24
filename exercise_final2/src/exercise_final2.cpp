#include <ros/ros.h>
#include <geometry_msgs/Twist.h>
#include <sensor_msgs/LaserScan.h>

double vel_lin_glob=0.4, vel_ang_glob = 0.0;
bool not_blocked_1 = true , not_blocked_2 = true;

void Radar(const sensor_msgs::LaserScan::ConstPtr& msg)
{ 
for (int i=0; i<40; ++i)
{
ROS_INFO("%f", msg->ranges[i]);
	if (msg->ranges[i] < 1){
	vel_lin_glob = 0.0;
	not_blocked_1 = false;
	}
	else {
	not_blocked_1=true;
	if (not_blocked_1 and not_blocked_2){
		vel_lin_glob = 0.4;
		vel_ang_glob = 0.0;
		}
	}
}



for (int i=320; i<360; ++i)
{
ROS_INFO("%f", msg->ranges[i]);
	if (msg->ranges[i] < 1){
	vel_lin_glob = 0.0;
	not_blocked_2 = false;
	}
	else {
	not_blocked_2=true;
	if (not_blocked_1 and not_blocked_2){
		vel_lin_glob = 0.4;
		vel_ang_glob = 0.0;
		}
	}
}

for (int i=40; i<120; ++i)
{
ROS_INFO("%f", msg->ranges[i]);
	if (msg->ranges[i] >= 1 and (not not_blocked_1 or not not_blocked_2)){
	vel_ang_glob = 0.4;
	}
	else {
	if (not not_blocked_1 or not not_blocked_2){
		vel_ang_glob = -0.4;
		}
	}
}

}



int main(int argc, char** argv) {
ros::init(argc, argv, "exercise_final2");

ros::NodeHandle nh;

ros::Publisher pub = nh.advertise<geometry_msgs::Twist>("cmd_vel", 1000);
ros::Subscriber sub = nh.subscribe("/scan", 100, Radar);

ros::Rate loop_rate(2);
geometry_msgs::Twist vel;


while (ros::ok())
{
vel.linear.x = vel_lin_glob;
vel.angular.z = vel_ang_glob;
pub.publish(vel);
ros::spinOnce();
loop_rate.sleep();

}
return 0;}
