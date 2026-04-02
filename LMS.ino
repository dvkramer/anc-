#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>

AudioInputI2S            micInput;
AudioAmplifier           amp1;           // Digital boost for Left
AudioAmplifier           amp2;           // Digital boost for Right
AudioOutputI2S           speakerOutput;
AudioControlSGTL5000     sgtl5000_1;

// Route Mic -> Amp -> Speaker
AudioConnection          patch1(micInput, 0, amp1, 0);
AudioConnection          patch2(amp1, 0, speakerOutput, 0);
AudioConnection          patch3(micInput, 1, amp2, 0);
AudioConnection          patch4(amp2, 0, speakerOutput, 1);

void setup() {
  Serial.begin(9600);
  AudioMemory(20);

  sgtl5000_1.enable();
  sgtl5000_1.volume(1.0); 

  // DIGITAL GAIN: Start at 5.0 and go up. 
  // If 1.0 is "normal," 10.0 is extremely loud/distorted.
  amp1.gain(5.0); 
  amp2.gain(5.0);

  Serial.println("Digital Boost Active.");
}

void loop() {}