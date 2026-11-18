#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/msg/float64_multi_array.hpp"
#include "mean_length.h"
using std::placeholders::_1;
class ArraySubscriber : public rclcpp::Node
{
public:
ArraySubscriber() : Node("array_subscriber")
{
subscription_=this->create_subscription<example_interfaces::msg::Float64MultiArray>(
"array_topic",10,std::bind(&ArraySubscriber::topic_callback,this,_1));
mean_pub_=this->create_publisher<example_interfaces::msg::Float64MultiArray>("mean_topic",10);
}
private:
void topic_callback(const example_interfaces::msg::Float64MultiArray::SharedPtr msg)
{
std::vector<double> lengths(msg->data.begin(),msg->data.end());
const double threshold=3.0;
auto mean_opt=meanLength(lengths);
if(mean_opt.has_value()){
RCLCPP_INFO(this->get_logger(),"Received array,mean: %.4f",mean_opt.value());
example_interfaces::msg::Float64MultiArray out_msg;
out_msg.data = {mean_opt.value()};
mean_pub_->publish(out_msg);
}else{
RCLCPP_INFO(this->get_logger(),"Received empty array,cannot compute mean");
}
std::size_t ge=countGreaterEqual(lengths,threshold);
RCLCPP_INFO(this->get_logger(),"Count>=%.1f: %zu",threshold,ge);
}

rclcpp::Subscription<example_interfaces::msg::Float64MultiArray>::SharedPtr subscription_;
rclcpp::Publisher<example_interfaces::msg::Float64MultiArray>::SharedPtr mean_pub_;
};
int main(int argc,char * argv[])
{
  rclcpp::init(argc,argv);
  rclcpp::spin(std::make_shared<ArraySubscriber>());
  rclcpp::shutdown();
  return 0;
}
