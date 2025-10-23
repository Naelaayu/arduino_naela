#define led1 2
#define led2 3
#define led3 4
#define led4 5

#define btnTenang 8
#define btnBesar 9
#define pot A0

int modeApi = 1;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);

  pinMode(btnTenang, INPUT_PULLUP);
  pinMode(btnBesar, INPUT_PULLUP);

  Serial.begin(9600);
  Serial.println("🔥 Flame Lamp dimulai...");
  Serial.println("Mode awal: Api Tenang");
}

void loop() {
  // Baca tombol
  if (digitalRead(btnTenang) == LOW) {
    modeApi = 1;
    Serial.println("🌙 Mode diubah ke: Api Tenang");
    delay(300);
  }
  if (digitalRead(btnBesar) == LOW) {
    modeApi = 2;
    Serial.println("🔥 Mode diubah ke: Api Besar");
    delay(300);
  }

  int potValue = analogRead(pot);
  int delayTime = map(potValue, 0, 1023, 30, 300);

  Serial.print("Mode: ");
  Serial.print((modeApi == 1) ? "Api Tenang" : "Api Besar");
  Serial.print(" | Kecepatan flicker: ");
  Serial.println(delayTime);

  if (modeApi == 1) {
    // 🌙 Mode Api Tenang – semua LED nyala lembut
    // LED tetap hidup tapi berganti acak lembut
    digitalWrite(led1, HIGH);
    delay(random(10, 50));
    digitalWrite(led2, HIGH);
    delay(random(10, 50));
    digitalWrite(led3, HIGH);
    delay(random(10, 50));
    digitalWrite(led4, HIGH);
    delay(random(10, 50));
  } else {
    // 🔥 Mode Api Besar – flicker acak dan cepat
    digitalWrite(led1, random(0, 2));
    digitalWrite(led2, random(0, 2));
    digitalWrite(led3, random(0, 2));
    digitalWrite(led4, random(0, 2));
  }

  delay(delayTime);
}
