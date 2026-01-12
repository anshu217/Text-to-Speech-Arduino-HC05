#include <SoftwareSerial.h>
#include <Talkie.h>

#include <Vocab_US_Large.h>   // REQUIRED for sp2_A, sp2_B, etc

SoftwareSerial BT(10, 11);   // RX, TX
Talkie voice;

String inputText = "";

void setup() {
  Serial.begin(9600);
  BT.begin(9600);

  Serial.println("Bluetooth TTS Ready");
}

void loop() {
  while (BT.available()) {
    char c = BT.read();

    if (c == '\n' || c == '\r') {
      speakText(inputText);
      inputText = "";
    } else {
      inputText += c;
    }
  }
}

/* ================= SPEAK FULL STRING ================= */
void speakText(String text) {
  text.toUpperCase();

  for (int i = 0; i < text.length(); i++) {
    const uint8_t* sound = spellChar(text[i]);
    if (sound != NULL) {
      voice.say(sound);
      delay(100);
    }
  }
}

/* ================= LETTER TO SOUND ================= */
const uint8_t* spellChar(char c) {
  switch (c) {
    case 'A': return sp2_A;
    case 'B': return sp2_B;
    case 'C': return sp2_C;
    case 'D': return sp2_D;
    case 'E': return sp2_E;
    case 'F': return sp2_F;
    case 'G': return sp2_G;
    case 'H': return sp2_H;
    case 'I': return sp2_I;
    case 'J': return sp2_J;
    case 'K': return sp2_K;
    case 'L': return sp2_L;
    case 'M': return sp2_M;
    case 'N': return sp2_N;
    case 'O': return sp2_O;
    case 'P': return sp2_P;
    case 'Q': return sp2_Q;
    case 'R': return sp2_R;
    case 'S': return sp2_S;
    case 'T': return sp2_T;
    case 'U': return sp2_U;
    case 'V': return sp2_V;
    case 'W': return sp2_W;
    case 'X': return sp2_X;
    case 'Y': return sp2_Y;
    case 'Z': return sp2_Z;
    case ' ': return NULL;   // space → silence
    default:  return NULL;   // NO sp2_PAUSE ❌
  }
}
