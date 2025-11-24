#include <ros/ros.h>
#include <geometry_msgs/Twist.h>
#include <sensor_msgs/LaserScan.h>

double vel_lin_glob=0.5, vel_ang_glob = 0.0;

void Radar(const sensor_msgs::LaserScan::ConstPtr& msg)
{ 
for (int i=0; i<20; ++i)
{
ROS_INFO("%f", msg->ranges[i]);
	if (msg->ranges[i] < 1){
	vel_lin_glob = vel_ang_glob = 0.0;
	}
}



for (int i=340; i<360; ++i)
{
ROS_INFO("%f", msg->ranges[i]);
	if (msg->ranges[i] < 1){
	vel_lin_glob = vel_ang_glob = 0.0;
	}
	
}
}



int main(int argc, char** argv) {
ros::init(argc, argv, "final_exercise1");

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
