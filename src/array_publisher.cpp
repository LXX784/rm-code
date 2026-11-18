#include <rclcpp/rclcpp.hpp>
#include <example_interfaces/msg/float64_multi_array.hpp>
#include <vector>

class ArrayPublisher : public rclcpp::Node
{
public:
ArrayPublisher():Node("array_publisher")
{
    publisher_=
this->create_publisher<example_interfaces::msg::Float64MultiArray>("array_topic",10);
timer_=this->create_wall_timer(
std::chrono::seconds(1),
std::bind(&ArrayPublisher::timerCallback,this)
);
index_=0;
}
private:
void timerCallback()
{
example_interfaces::msg::Float64MultiArray msg;
std::vector<double> g1={1.0,2.0,3.0,4.0,5.0};
std::vector<double> g2={2.0,4.0,6.0};
std::vector<double> g3={};
std::vector<std::vector<double>> data_list = {g1,g2,g3};
msg.data = data_list[index_];
publisher_->publish(msg);
RCLCPP_INFO(this->get_logger(),"Publish array,size:%zu",msg.data.size());
index_=(index_+1)%data_list.size();
}
rclcpp::Publisher<example_interfaces::msg::Float64MultiArray>::SharedPtr publisher_;
rclcpp::TimerBase::SharedPtr timer_;
int index_;
};

int main(int argc,char **argv)
{rclcpp::init(argc,argv);

rclcpp::spin(std::make_shared<ArrayPublisher>());
rclcpp::shutdown();
return 0;
}
