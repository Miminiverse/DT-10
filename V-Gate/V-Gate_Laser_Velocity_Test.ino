// Define Global Variables
const byte laserReceiverPin1 = 2; // INT(0) - All 3 Top Lasers connected here
const byte laserReceiverPin2 = 3; // INT(1) - All 3 Bottom Lasers connected here

const double distanceMeters = 0.050; // Distance between top and bottom lasers (50 mm)

// use unsigned for micro(), not double
volatile unsigned long time1Broken = 0;
volatile unsigned long time2Broken = 0;

// State Machine logic:
// 0 = Ready for a new object
// 1 = Top zone broken, waiting for Bottom zone
// 2 = Bottom zone broken, ready to calculate
volatile byte gateState = 0; 

// Variable to track state changes so we can print safely in the loop
byte lastGateState = 0; 

void setup() {
  Serial.begin(2000000); 

  pinMode(laserReceiverPin1, INPUT);
  pinMode(laserReceiverPin2, INPUT);

  // Attach interrupts exactly ONCE in setup.
  attachInterrupt(digitalPinToInterrupt(laserReceiverPin1), passedThrough1, FALLING); 
  attachInterrupt(digitalPinToInterrupt(laserReceiverPin2), passedThrough2, FALLING); 

  Serial.println("--- SYSTEM RESET & READY ---");
}

void loop() {
  
  // DEBUG PRINTS: Safely check if the state changed, and print exactly once per state.
  if (gateState != lastGateState) {
    if (gateState == 1) {
      Serial.println("--- TOP ZONE TRIGGERED (Timer Started) ---");
    } else if (gateState == 2) {
      Serial.println("--- BOTTOM ZONE TRIGGERED (Timer Stopped) ---");
    } else if (gateState == 0) {
      Serial.println("--- SYSTEM RESET & READY ---");
      Serial.println(); // Add a blank line for readability between drops
    }
    lastGateState = gateState; // Update the tracker
  }

  // Timeout check: If Top broke, but Bottom hasn't broken within 2 seconds
  if (gateState == 1) {
    if ((micros() - time1Broken) > 2000000UL) { 
      Serial.println("Error: 2 seconds passed. Object never reached bottom! Resetting...");
      gateState = 0; // Reset the state machine
    }   
  }   

  // Both zones broken successfully
  if (gateState == 2) { 
    
    // Calculate time and velocity
    double timeDifferencesec = (time2Broken - time1Broken) / 1000000.0;
    
    if (timeDifferencesec > 0) {
      double Velocity = distanceMeters / timeDifferencesec;
      
      Serial.print("Time Laser 1 (Top):    ");
      Serial.println(time1Broken);
      Serial.print("Time Laser 2 (Bottom): ");
      Serial.println(time2Broken);
      Serial.print("Time difference:       ");
      Serial.print(timeDifferencesec, 6);
      Serial.println(" seconds");
      Serial.print("Velocity:              ");
      Serial.print(Velocity, 4);
      Serial.println(" m/s");
    } else {
      Serial.println("Measurement Error: Bad timing data.");
    }

    // Give the large object time to fully exit the bottom lasers 
    // before we allow the state machine to reset.
    delay(1000); 
    
    gateState = 0; // Re-arm the system for the next object
  }
}

// Interrupt Service Routine 1 (Top Zone)
void passedThrough1() {
  // Only record time if the system is completely ready for a NEW object
  if (gateState == 0) {
    time1Broken = micros(); 
    gateState = 1;  
  }
}

// Interrupt Service Routine 2 (Bottom Zone)
void passedThrough2() {
  // Only record time if the Top Zone was successfully broken first
  if (gateState == 1) {
    time2Broken = micros(); 
    gateState = 2;  
  }
}