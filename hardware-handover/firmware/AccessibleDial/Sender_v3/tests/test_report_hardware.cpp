#include "report_hardware.h"
#include <cassert>
#include <cstring>
#include <iostream>
using namespace ReportHardware;
int main(){
 static_assert(SDA==8&&SCL==9,"I2C report mismatch");
 static_assert(LCD_CS==10&&LCD_MOSI==11&&LCD_SCK==12&&LCD_DC==13&&LCD_RST==14,"LCD report mismatch");
 static_assert(ANGLE_COUNTS==4096&&LCD_WIDTH==240&&LCD_HEIGHT==240,"Report dimensions mismatch");
 constexpr int bad[]={8,9,8};static_assert(!uniquePins(bad,3),"Duplicate not detected");
 for(unsigned i=0;i<256;i++)assert((magnetHealth(i)==SensorHealth::Healthy)==((i&0x38)==0x20));
 assert(magnetHealth(0)==SensorHealth::MagnetMissing);
 assert(magnetHealth(0x30)==SensorHealth::MagnetWeak);
 assert(magnetHealth(0x28)==SensorHealth::MagnetStrong);
 assert(magnetHealth(0x38)==SensorHealth::MagnetInvalid);
 assert(!std::strcmp(healthName(SensorHealth::Stale),"STALE"));
 std::cout<<"PASS: report pin mapping, collisions, dimensions, 256 sensor status codes\n";
}
