#include <Arduino.h>
#include "AudioGeneratorAAC.h"
#include "AudioOutputI2S.h"
#include "AudioFileSourcePROGMEM.h"
#include "sampleaac.h"

AudioFileSourcePROGMEM *in;
AudioGeneratorAAC *aac;
AudioOutputI2S *out;

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("=== I2S Audio Test ESP32-S3 ===");

    // Fuente de audio en memoria
    in = new AudioFileSourcePROGMEM(sampleaac, sizeof(sampleaac));

    // Decoder AAC
    aac = new AudioGeneratorAAC();

    // Salida I2S (MAX98357A)
    out = new AudioOutputI2S();

    // Pines recomendados ESP32-S3 → MAX98357A
    out->SetPinout(41, 42, 2);  // BCLK, LRC, DOUT

    out->SetGain(0.2);

    Serial.println("Starting AAC...");
    aac->begin(in, out);
}

void loop() {
    if (aac->isRunning()) {
        aac->loop();
    } else {
        aac->stop();
        Serial.println("Sound Generator finished");
        delay(2000);
    }
}