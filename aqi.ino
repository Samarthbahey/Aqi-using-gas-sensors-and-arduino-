// Define the pin for sensor analog output
#define SENSOR_AO A0

// Variables to store sensor data
int analogValue;

// Function to calculate AQI
int calculateAQI(float concentration) {
  if (concentration < 0.0) {
    return 0;
  } else if (concentration <= 12.0) {
    return map(concentration, 0.0, 12.0, 0, 50);
  } else if (concentration <= 35.4) {
    return map(concentration, 12.1, 35.4, 51, 100);
  } else if (concentration <= 55.4) {
    return map(concentration, 35.5, 55.4, 101, 150);
  } else if (concentration <= 150.4) {
    return map(concentration, 55.5, 150.4, 151, 200);
  } else if (concentration <= 250.4) {
    return map(concentration, 150.5, 250.4, 201, 300);
  } else if (concentration <= 350.4) {
    return map(concentration, 250.5, 350.4, 301, 400);
  } else if (concentration <= 500.4) {
    return map(concentration, 350.5, 500.4, 401, 500);
  } else {
    return 500;
  }
}

void setup() {
  // Initialize Serial communication
  Serial.begin(9600);

  // Set sensor pin as input
  pinMode(SENSOR_AO, INPUT);
}

void loop() {
  // Read analog output from sensor
  analogValue = analogRead(SENSOR_AO);

  // Convert analog value to concentration (example conversion factor)
  float concentration = map(analogValue, 0, 1023, 0, 100);

  // Calculate AQI
  int AQI = calculateAQI(concentration);

  // Print real-time AQI
  Serial.print("Real-time AQI: ");
  Serial.println(AQI);

  // Delay before next reading
  delay(1000);
}
