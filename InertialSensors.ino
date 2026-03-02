/* This example reads the raw values from the accelerometer,
magnetometer, and gyro on the Zumo 32U4, and prints those raw
values to the serial monitor.

The accelerometer readings can be converted to units of g using
the sensitivity specified in the LSM303 or LSM6DS33 datasheet.
The default full-scale (FS) setting is +/- 2 g, so the conversion
factor is 0.061 mg/LSB (least-significant bit).  A raw reading of
16384 would correspond to 1 g.

The gyro readings can be converted to degrees per second (dps)
using the sensitivity specified in the L3GD20H or LSM6DS33
datasheet.  The default sensitivity is 8.75 mdps/LSB (least-
significant bit).  A raw reading of 10285 would correspond to
90 dps.

The magnetometer readings are more difficult to interpret and
will usually require calibration. */

#include <Wire.h>
#include <Zumo32U4.h>

Zumo32U4IMU imu;

char report[120];
long ax_sum=0, ay_sum=0, az_sum=0; 
long gx_sum=0, gy_sum=0, gz_sum=0; 
long mx_sum=0, my_sum=0, mz_sum=0;

float ax_off = 0, ay_off = 0, az_off = 0;
float gx_off = 0, gy_off = 0, gz_off = 0;
float mx_off = 0, my_off = 0, mz_off = 0;

void setup()
{
  Wire.begin();

  if (!imu.init())
  {
    // Failed to detect the compass.
    ledRed(1);
    while(1)
    {
      Serial.println(F("Failed to initialize IMU sensors."));
      delay(100);
    }
  }

  imu.enableDefault();

  for (int i =0; i<500; i++){
    imu.read();
    ax_sum+= imu.a.x;
    ay_sum+= imu.a.y;
    az_sum+= imu.a.z;

    gx_sum += imu.g.x;
    gy_sum += imu.g.y;
    gz_sum += imu.g.z;

    mx_sum += imu.m.x;
    my_sum += imu.m.y;
    mz_sum += imu.m.z;
    delay(5);
  }
  
  Serial.print(" ");
  Serial.println(az_off);
}

void loop()
{
  ax_off = ax_sum / 500;
  ay_off = ay_sum / 500;
  az_off = az_sum / 500;
  gx_off = gx_sum / 500;
  gy_off = gy_sum / 500;
  gz_off = gz_sum / 500;
  mx_off = mx_sum / 500;
  my_off = my_sum / 500;
  mz_off = mz_sum / 500;

  Serial.println("Offsets calculés :");
  Serial.print("Accel : "); Serial.print(ax_off); Serial.print(" ");
  Serial.print(ay_off);
  
    imu.read();
    // Valeurs corrigées 
    float ax = imu.a.x - ax_off;
    float ay = imu.a.y - ay_off;
    float az = imu.a.z - az_off;

    // snprintf_P(report, sizeof(report),
    //   PSTR("A: %6d %6d %6d    M: %6d %6d %6d    G: %6d %6d %6d"),
    //   ax, ay, az);
    // Serial.println(report);
  delay(100);
   
  }