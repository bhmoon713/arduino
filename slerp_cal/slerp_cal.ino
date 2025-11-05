#include <Arduino.h>

// Define a struct to represent a quaternion
struct Quaternion {
  float w;
  float x;
  float y;
  float z;
};

// Function to calculate the quaternion midpoint (slerp)
Quaternion slerp(const Quaternion& q0, const Quaternion& q1, float t) {
  // Calculate the dot product of q0 and q1
  float dot_product = q0.w * q1.w + q0.x * q1.x + q0.y * q1.y + q0.z * q1.z;

  // Check for quaternion inversion to take the shorter path
  if (dot_product < 0.0) {
    dot_product = -dot_product;
    // Invert one of the quaternions
    Quaternion q1_inverted = {-q1.w, -q1.x, -q1.y, -q1.z};
    return {
        (1 - t) * q0.w + t * q1_inverted.w,
        (1 - t) * q0.x + t * q1_inverted.x,
        (1 - t) * q0.y + t * q1_inverted.y,
        (1 - t) * q0.z + t * q1_inverted.z};
  }

  // Calculate the angle between q0 and q1
  float theta = acos(dot_product);

  // Calculate the slerp interpolation factors
  float sin_theta = sin(theta);
  float factor0 = sin((1 - t) * theta) / sin_theta;
  float factor1 = sin(t * theta) / sin_theta;

  // Compute the slerp interpolation
  return {
      factor0 * q0.w + factor1 * q1.w,
      factor0 * q0.x + factor1 * q1.x,
      factor0 * q0.y + factor1 * q1.y,
      factor0 * q0.z + factor1 * q1.z};
}

void setup() {
  Serial.begin(115200);

  // Define two example quaternions
  Quaternion q0 = {1, 0.0, 0.0, 0.0}; // Example quaternion 1
  Quaternion q1 = {0.0, 1.0, 0.0, 0.0}; // Example quaternion 2

  // Interpolate between the quaternions with t = 0.5
  float t = 0.5;
  Quaternion midpoint = slerp(q0, q1, t);

  // Print the result
  Serial.print("Quaternion Midpoint: ");
  Serial.print(midpoint.w);
  Serial.print(", ");
  Serial.print(midpoint.x);
  Serial.print(", ");
  Serial.print(midpoint.y);
  Serial.print(", ");
  Serial.println(midpoint.z);
}

void loop() {
  // Nothing to do in the loop
}
