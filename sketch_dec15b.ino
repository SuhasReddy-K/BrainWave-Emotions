#define SAMPLE_RATE 256 // Sampling rate in Hz (samples per second)
#define EEG_PIN A0 // Pin where EEG sensor output is connected
#define THRESHOLD 100 // Threshold for detecting brainwave activity

// Emotion priorities (higher value means higher priority)
#define ANGER_PRIORITY 5
#define FEAR_PRIORITY 4
#define SAD_PRIORITY 3
#define DEPRESSED_PRIORITY 2
#define HAPPY_PRIORITY 1

// Variables
unsigned long lastSampleTime = 0;
int sampleInterval = 1000 / SAMPLE_RATE; // Time between samples in microseconds
int eegSignal = 0; // Variable to store EEG data
int thresholdCrossings = 0; // Counter for threshold crossings
int emotionPriority = 0; // Highest priority emotion detected
String highestPriorityEmotion = ""; // Highest priority emotion detected

void setup() {
  Serial.begin(115200); // Start serial communication
}

void loop() {
  unsigned long currentTime = micros(); // Get the current time in microseconds

  // Sample the EEG data at the desired rate
  if (currentTime - lastSampleTime >= sampleInterval) {
    // Read the analog signal from the EEG sensor
    eegSignal = analogRead(EEG_PIN);

    // Check if the signal crosses the threshold, indicating emotional activity
    if (eegSignal > THRESHOLD) {
      thresholdCrossings++;
    }

    // Display the signal and a simple threshold crossing count (for debugging)
    Serial.print("EEG Signal: ");
    Serial.print(eegSignal);
    Serial.print(" Threshold Crossings: ");
    Serial.println(thresholdCrossings);

    // Determine the detected emotion based on threshold crossings
    if (thresholdCrossings > 80) {
      detectEmotion("Anger", ANGER_PRIORITY);
    } else if (thresholdCrossings > 60) {
      detectEmotion("Fear", FEAR_PRIORITY);
    } else if (thresholdCrossings > 40) {
      detectEmotion("Sad", SAD_PRIORITY);
    } else if (thresholdCrossings > 20) {
      detectEmotion("Depressed", DEPRESSED_PRIORITY);
    } else if (thresholdCrossings > 12) {
      detectEmotion("Happy", HAPPY_PRIORITY);
    }

    // Stop after 1000 readings
    if (thresholdCrossings >= 1000) {
      Serial.println("1000 readings completed.");
      provideSuggestions();
      while (1) {} // Stop the program
    }
  }
}

// Function to detect emotion and update highest priority emotion
void detectEmotion(String emotion, int priority) {
  if (priority > emotionPriority) {
    emotionPriority = priority;
    highestPriorityEmotion = emotion;
  }
}

// Function to provide suggestions based on highest priority emotion
void provideSuggestions() {
  Serial.print("Highest Priority Emotion: ");
  Serial.println(highestPriorityEmotion);

  if (highestPriorityEmotion == "Anger") {
    Serial.println("Suggestions:");
    Serial.println("1. Take a few deep breaths.");
    Serial.println("2. Engage in physical activity.");
    Serial.println("3. Practice relaxation techniques.");
  } else if (highestPriorityEmotion == "Fear") {
    Serial.println("Suggestions:");
    Serial.println("1. Identify the source of fear.");
    Serial.println("2. Challenge negative thoughts.");
    Serial.println("3. Seek support from loved ones.");
  } else if (highestPriorityEmotion == "Sad") {
    Serial.println("Suggestions:");
    Serial.println("1. Allow yourself to feel emotions.");
    Serial.println("2. Engage in activities that bring joy.");
    Serial.println("3. Seek support from loved ones or professionals.");
  } else if (highestPriorityEmotion == "Depressed") {
    Serial.println("Suggestions:");
    Serial.println("1. Seek professional help.");
    Serial.println("2. Engage in activities that bring joy.");
    Serial.println("3. Practice self-care.");
  } else if (highestPriorityEmotion == "Happy") {
    Serial.println("Suggestions:");
    Serial.println("1. Continue engaging in activities that bring joy.");
    Serial.println("2. Share your happiness with others.");
    Serial.println("3. Practice gratitude.");
  }
}
