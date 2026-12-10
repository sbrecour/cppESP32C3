#include <Arduino.h>
#include <Wire.h>
#include <ADXL345_WE.h>
#include <WiFi.h>
#include <LittleFS.h>
#include <ESPAsyncWebServer.h>

const int SDA_PIN = 6;
const int SCL_PIN = 7;
const int LED_PIN = 8;              // blaue LED, leuchtet bei LOW
const char *WLAN_NAME = "Sturzerkennung";

ADXL345_WE adxl(0x53);              // I2C, Adresse 0x53 (SDO an GND)
AsyncWebServer server(80);          // global: muss nach setup() weiterleben
AsyncWebSocket ws("/ws");           // WebSocket unter ws://192.168.4.1/ws
unsigned long letzteSendung = 0;    // millis() der letzten Nachricht an die Browser
volatile bool ledUmschalten = false; // Merker: gesetzt im Webserver-Task, abgearbeitet in loop()
bool ledAn = false;

// Laeuft im Task des Webservers, nicht in loop(): nur den Merker setzen,
// kein delay, keine LED, kein Senden.
void wsEreignis(AsyncWebSocket *server, AsyncWebSocketClient *client,
                AwsEventType typ, void *arg, uint8_t *data, size_t len) {
    if (typ != WS_EVT_DATA) {
        return;
    }
    AwsFrameInfo *info = (AwsFrameInfo *)arg;
    // nur vollstaendige Textnachrichten in einem Stueck
    bool ganzeTextNachricht = info->final && info->index == 0
                              && info->len == len && info->opcode == WS_TEXT;
    if (ganzeTextNachricht && len == 3 && memcmp(data, "led", 3) == 0) {
        ledUmschalten = true;
    }
}

void setup() {
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, HIGH);    // HIGH = aus
    delay(2000);                    // USB-CDC: Zeit, bis der Monitor verbunden ist

    WiFi.mode(WIFI_AP);
    if (WiFi.softAP(WLAN_NAME)) {   // offenes Netz ohne Passwort
        WiFi.setTxPower(WIFI_POWER_8_5dBm);  // SuperMini-Antenne: volle Leistung unsichtbar, 11 dBm schlechter
        Serial.print("Accesspoint laeuft, IP: ");
        Serial.println(WiFi.softAPIP());
    } else {
        Serial.println("Accesspoint konnte nicht gestartet werden");
    }

    if (LittleFS.begin()) {
        ws.onEvent(wsEreignis);
        server.addHandler(&ws);     // vor serveStatic, sonst faengt das "/ws" ab
        // "/" im Browser = Wurzel von LittleFS, ohne Dateiname -> index.html
        server.serveStatic("/", LittleFS, "/").setDefaultFile("index.html");
        server.onNotFound([](AsyncWebServerRequest *request) {
            request->send(404, "text/plain", "Nicht gefunden");
        });
        server.begin();
        Serial.println("Webserver laeuft");
    } else {
        Serial.println("LittleFS fehlt: Upload Filesystem Image vergessen?");
    }

    Wire.begin(SDA_PIN, SCL_PIN);   // Bus selbst starten, die Bibliothek tut das nicht
    if (!adxl.init()) {             // weckt den Sensor, volle Aufloesung, prueft Verbindung
        Serial.println("ADXL345 nicht gefunden!");
    }
    adxl.setRange(ADXL345_RANGE_16G);           // Messbereich +-16 g
    adxl.setDataRate(ADXL345_DATA_RATE_100);    // Sensor misst intern mit 100 Hz
}

void loop() {
    xyzFloat g;                     // x, y, z als float
    if (adxl.getGValues(&g)) {      // true = Werte gelesen, schon in g
        Serial.printf("x=%6.3f  y=%6.3f  z=%6.3f  g\n", g.x, g.y, g.z);
    } else {
        Serial.println("Lesefehler");
    }

    if (millis() - letzteSendung >= 1000) {     // einmal pro Sekunde
        letzteSendung = millis();
        ws.textAll(String(millis() / 1000));    // Sekunden seit Start an alle Browser
    }
    if (ledUmschalten) {
        ledUmschalten = false;
        ledAn = !ledAn;
        digitalWrite(LED_PIN, ledAn ? LOW : HIGH);
        ws.textAll(ledAn ? "led:an" : "led:aus");   // Rueckmeldung an alle Browser
    }
    ws.cleanupClients();            // getrennte Browser aufraeumen
    delay(100);                     // 10 Werte pro Sekunde
}