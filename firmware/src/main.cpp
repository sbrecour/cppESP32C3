#include <Arduino.h>
#include <Wire.h>
#include <ADXL345_WE.h>
#include <WiFi.h>
#include <LittleFS.h>
#include <ESPAsyncWebServer.h>

const int SDA_PIN = 6;
const int SCL_PIN = 7;
const char *WLAN_NAME = "Sturzerkennung";

ADXL345_WE adxl(0x53);              // I2C, Adresse 0x53 (SDO an GND)
AsyncWebServer server(80);          // global: muss nach setup() weiterleben
AsyncWebSocket ws("/ws");           // WebSocket unter ws://192.168.4.1/ws

// Merker: gesetzt im Webserver-Task, abgearbeitet in loop()
volatile bool neuerClient = false;
volatile bool resetGedrueckt = false;

// Demo-Ablauf (wird spaeter durch Alarmablauf aus der Bibliothek ersetzt)
const char *ZUSTAENDE[] = {"ueberwachen", "countdown", "notruf", "abgebrochen"};
const unsigned long DAUER_MS[] = {5000, 10000, 5000, 5000};
const int ANZAHL_ZUSTAENDE = 4;
const int COUNTDOWN = 1;            // Index von "countdown"
int zustand = 0;
unsigned long zustandSeit = 0;      // millis() beim letzten Zustandswechsel

// Schickt den aktuellen Zustand als JSON an alle Browser, z. B.
// {"zustand":"notruf"} oder {"zustand":"countdown","rest_ms":7300}.
// Beim Countdown nur die Restzeit, herunterzaehlen tut die Seite selbst.
void zustandSenden(unsigned long jetzt) {
    char nachricht[64];
    if (zustand == COUNTDOWN) {
        unsigned long rest = DAUER_MS[COUNTDOWN] - (jetzt - zustandSeit);
        snprintf(nachricht, sizeof(nachricht),
                 "{\"zustand\":\"countdown\",\"rest_ms\":%lu}", rest);
    } else {
        snprintf(nachricht, sizeof(nachricht),
                 "{\"zustand\":\"%s\"}", ZUSTAENDE[zustand]);
    }
    ws.textAll(nachricht);
}

// Laeuft im Task des Webservers, nicht in loop(): nur Merker setzen,
// kein delay, kein Senden.
void wsEreignis(AsyncWebSocket *server, AsyncWebSocketClient *client,
                AwsEventType typ, void *arg, uint8_t *data, size_t len) {
    if (typ == WS_EVT_CONNECT) {
        neuerClient = true;         // loop() schickt den aktuellen Zustand
        return;
    }
    if (typ != WS_EVT_DATA) {
        return;
    }
    AwsFrameInfo *info = (AwsFrameInfo *)arg;
    // nur vollstaendige Textnachrichten in einem Stueck
    bool ganzeTextNachricht = info->final && info->index == 0
                              && info->len == len && info->opcode == WS_TEXT;
    if (ganzeTextNachricht && len == 5 && memcmp(data, "reset", 5) == 0) {
        resetGedrueckt = true;
    }
}

void setup() {
    Serial.begin(115200);
    delay(2000);                    // USB-CDC: Zeit, bis der Monitor verbunden ist

    WiFi.mode(WIFI_AP);
    if (WiFi.softAP(WLAN_NAME, nullptr, 1, 0, 8)) {  // offen, Kanal 1, sichtbar, bis zu 8 Geraete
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

    zustandSeit = millis();
}

void loop() {
    xyzFloat g;                     // x, y, z als float
    if (adxl.getGValues(&g)) {      // true = Werte gelesen, schon in g
        Serial.printf("x=%6.3f  y=%6.3f  z=%6.3f  g\n", g.x, g.y, g.z);
    } else {
        Serial.println("Lesefehler");
    }

    unsigned long jetzt = millis();
    bool senden = false;            // nur bei Zustandswechsel senden, nicht dauernd
    if (resetGedrueckt) {
        resetGedrueckt = false;
        zustand = 0;
        zustandSeit = jetzt;
        senden = true;
    }
    if (jetzt - zustandSeit >= DAUER_MS[zustand]) {
        zustand = (zustand + 1) % ANZAHL_ZUSTAENDE;
        zustandSeit = jetzt;
        senden = true;
    }
    if (neuerClient) {
        neuerClient = false;
        senden = true;              // alle bekommen den Stand noch einmal, schadet nicht
    }
    if (senden) {
        zustandSenden(jetzt);
    }
    ws.cleanupClients();            // getrennte Browser aufraeumen
    delay(100);                     // 10 Werte pro Sekunde
}