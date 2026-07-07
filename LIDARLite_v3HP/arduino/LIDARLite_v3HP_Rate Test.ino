/**
 * LIDARLite I2C Uncertainty & Data Rate Test
 * Measures 100 data points at a specified interval,
 * then outputs statistical analysis (Mean, Min, Max, StDev).
 */

/**ISSUE:
 There is a known issue with the wire library and the LIDARLite_v3HP.cpp.
 Before running this test, please apply the following fix to the LIDAR-Lite library:
 Add #define LEGACY_I2C into LIDARLite_v3HP.cpp file in the LIDAR-Lite library and remove the broken LIDARLite_v4LED.cpp file.
*/

#include <Wire.h>
#include <LIDARLite.h>
#include <math.h>

// --- CONFIGURATION ---
const int TOTAL_SAMPLES = 100;
// Adjust this to change your data rate frequency (e.g., 20000 microsec = 50 Hz)
// 25HZ - 40000
// 50HZ - 20000
// 100HZ - 10000

const unsigned long SAMPLE_INTERVAL_MICROS = 10000;

// Globals
LIDARLite lidarLite;
int readings[TOTAL_SAMPLES];
unsigned long timestamps[TOTAL_SAMPLES];

void setup()
{
  // High baud rate to prevent serial buffer bottlenecks at fast data rates
  Serial.begin(115200);
  while (!Serial)
    ;

  lidarLite.begin(0, true); // Default config, I2C at 400 kHz
  lidarLite.configure(1);   // Try 0 for default, or alternate modes (1-5) for different rates

  Serial.println("--- LIDAR-Lite Uncertainty Test ---");
  Serial.print("Target interval: ");
  Serial.print(SAMPLE_INTERVAL_MICROS);
  Serial.println(" us");
  Serial.println("Press any key or reset to start a 100-point collection...");

  while (Serial.available() == 0)
  {
  }
  while (Serial.available() > 0)
    Serial.read();
  executeTest();
}

void loop()
{
  // Do nothing in the loop. Reset the Arduino or send a character to run again.
}

void executeTest()
{
  Serial.println("\nCollecting 100 points...");

  int cal_cnt = 0;
  unsigned long lastSampleTime = micros();
  int count = 0;

  while (count < TOTAL_SAMPLES)
  {
    unsigned long now = micros();

    // Strict hardware timing check using micros()
    if (now - lastSampleTime >= SAMPLE_INTERVAL_MICROS)
    {
      lastSampleTime = now;
      timestamps[count] = now;

      // Periodic receiver bias correction every 100 readings
      if (cal_cnt == 0)
      {
        readings[count] = lidarLite.distance(); // With bias correction
      }
      else
      {
        readings[count] = lidarLite.distance(false); // Without bias correction
      }

      cal_cnt = (cal_cnt + 1) % 100;
      count++;
    }
  }

  // --- STATISTICAL ANALYSIS ---
  long sum = 0;
  int min_dist = 9999;
  int max_dist = -9999;

  Serial.println("\n--- Raw Data (Index, Distance CM, Timestamp US) ---");
  for (int i = 0; i < TOTAL_SAMPLES; i++)
  {
    Serial.print(i);
    Serial.print(",");
    Serial.print(readings[i]);
    Serial.print(",");
    Serial.println(timestamps[i]);

    sum += readings[i];
    if (readings[i] < min_dist)
      min_dist = readings[i];
    if (readings[i] > max_dist)
      max_dist = readings[i];
  }

  float mean = (float)sum / TOTAL_SAMPLES;

  // Calculate Standard Deviation (Fluctuation / Uncertainty)
  float varianceSum = 0;
  for (int i = 0; i < TOTAL_SAMPLES; i++)
  {
    varianceSum += pow(readings[i] - mean, 2);
  }
  float stDev = sqrt(varianceSum / (TOTAL_SAMPLES - 1));

  // Calculate actual average achieved sample rate
  float totalDurationSec = (float)(timestamps[TOTAL_SAMPLES - 1] - timestamps[0]) / 1000000.0;
  float actualRateHz = (TOTAL_SAMPLES - 1) / totalDurationSec;

  // Print Summary
  Serial.println("\n--- Statistical Summary ---");
  Serial.print("Samples collected: ");
  Serial.println(TOTAL_SAMPLES);
  Serial.print("Actual Data Rate : ");
  Serial.print(actualRateHz);
  Serial.println(" Hz");
  Serial.print("Minimum Distance : ");
  Serial.print(min_dist);
  Serial.println(" cm");
  Serial.print("Maximum Distance : ");
  Serial.print(max_dist);
  Serial.println(" cm");
  Serial.print("Mean (Average)   : ");
  Serial.print(mean, 2);
  Serial.println(" cm");
  Serial.print("Standard Dev (σ) : ");
  Serial.print(stDev, 2);
  Serial.println(" cm (Uncertainty)");
  Serial.print("Peak-to-Peak Fluc: ");
  Serial.print(max_dist - min_dist);
  Serial.println(" cm");
}