#include <Arduino.h>
#include "driver/twai.h"

// ==========================================
// 1. Definition des broches
// ==========================================

#define CAN_TX GPIO_NUM_5
#define CAN_RX GPIO_NUM_21

#define RELAIS_PIN 26

// Relais actif a LOW
#define RELAIS_ON LOW
#define RELAIS_OFF HIGH

// ==========================================
// 2. Parametres du projet
// ==========================================

#define SEUIL_TEMP 10

#define ID_TEMPERATURE 0x100
#define ID_RETOUR 0x101

// Delai maximal sans reception : 25 secondes
#define TIMEOUT_CAN 25000

bool ventilateur = false;
bool temperatureRecue = false;

unsigned long derniereReception = 0;

// ==========================================
// 3. Initialisation
// ==========================================

void setup()
{
    Serial.begin(115200);

    // Ventilateur arrete au demarrage
    digitalWrite(RELAIS_PIN, RELAIS_OFF);
    pinMode(RELAIS_PIN, OUTPUT);

    // Configuration generale du CAN
    twai_general_config_t g_config =
        TWAI_GENERAL_CONFIG_DEFAULT(
            CAN_TX, CAN_RX, TWAI_MODE_NORMAL);

    // Debit CAN : 125 kbit/s
    twai_timing_config_t t_config =
        TWAI_TIMING_CONFIG_125KBITS();

    // Accepter toutes les trames
    twai_filter_config_t f_config =
        TWAI_FILTER_CONFIG_ACCEPT_ALL();

    // Installation du pilote CAN
    if (twai_driver_install(
        &g_config, &t_config, &f_config) != ESP_OK)
    {
        Serial.println("Erreur installation CAN");

        while (true)
        {
            delay(1000);
        }
    }

    // Demarrage du bus CAN
    if (twai_start() != ESP_OK)
    {
        Serial.println("Erreur demarrage CAN");

        while (true)
        {
            delay(1000);
        }
    }

    Serial.println("==============================");
    Serial.println("ECU 2 : VENTILATEUR");
    Serial.println("Initialisation CAN : OK");
    Serial.println("Debit : 125 kbit/s");
    Serial.println("Seuil : 10 C");
    Serial.println("Attente de la temperature...");
    Serial.println("==============================");
}

// ==========================================
// 4. Programme principal
// ==========================================

void loop()
{
    twai_message_t message;

    // Attendre une trame CAN
    if (twai_receive(
        &message, pdMS_TO_TICKS(100)) == ESP_OK)
    {
        // Verifier la trame recue
        if (!message.extd &&
            !message.rtr &&
            message.identifier == ID_TEMPERATURE &&
            message.data_length_code == 1)
        {
            derniereReception = millis();
            temperatureRecue = true;

            // Recuperer la temperature
            int temperature = message.data[0];

            Serial.println("------------------------------");
            Serial.println("[RX] Trame CAN recue");

            Serial.print("ID : 0x");
            Serial.println(message.identifier, HEX);

            Serial.print("DLC : ");
            Serial.println(message.data_length_code);

            Serial.print("DATA : 0x");
            Serial.println(message.data[0], HEX);

            Serial.print("Temperature recue : ");
            Serial.print(temperature);
            Serial.println(" C");

            // ==================================
            // 5. Commande du ventilateur
            // ==================================

            if (temperature > SEUIL_TEMP)
            {
                digitalWrite(RELAIS_PIN, RELAIS_ON);

                ventilateur = true;

                Serial.println("Temperature elevee");
                Serial.println("Relais : ACTIVE");
                Serial.println("Ventilateur : ON");
            }
            else
            {
                digitalWrite(RELAIS_PIN, RELAIS_OFF);

                ventilateur = false;

                Serial.println("Temperature normale");
                Serial.println("Relais : DESACTIVE");
                Serial.println("Ventilateur : OFF");
            }

            // ==================================
            // 6. Envoi du retour d'etat
            // ==================================

            twai_message_t retour = {};

            retour.identifier = ID_RETOUR;
            retour.extd = 0;
            retour.rtr = 0;
            retour.data_length_code = 1;

            // 1 = ON et 0 = OFF
            retour.data[0] = ventilateur ? 1 : 0;

            if (twai_transmit(
                &retour,
                pdMS_TO_TICKS(100)) == ESP_OK)
            {
                Serial.println("[TX] Retour mis en file");

                Serial.println("ID : 0x101");
                Serial.println("DLC : 1");

                Serial.print("DATA : 0x");
                Serial.println(retour.data[0], HEX);
            }
            else
            {
                Serial.println("Erreur envoi retour CAN");
            }

            Serial.println("------------------------------");
        }
    }

    // ======================================
    // 7. Detection de perte de communication
    // ======================================

    if (temperatureRecue &&
        millis() - derniereReception > TIMEOUT_CAN)
    {
        digitalWrite(RELAIS_PIN, RELAIS_OFF);

        ventilateur = false;
        temperatureRecue = false;

        Serial.println("ALERTE : Communication CAN perdue");
        Serial.println("Ventilateur arrete");
    }
}