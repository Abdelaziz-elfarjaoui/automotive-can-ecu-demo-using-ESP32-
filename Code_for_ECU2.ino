#include <Arduino.h>
#include "driver/twai.h"

// ==========================================
// 1. Definition des broches
// ==========================================

#define LM35_PIN 34
#define CAN_TX GPIO_NUM_5
#define CAN_RX GPIO_NUM_21
#define ID_TEMPERATURE 0x100
#define ID_RETOUR 0x101

#define PERIODE 10000

unsigned long dernierEnvoi = 0;
bool premierEnvoi = true;

// ==========================================
// 2. Initialisation
// ==========================================

void setup()
{
    Serial.begin(115200);

    analogReadResolution(12);

    // Configuration du controleur CAN
    twai_general_config_t g_config =
        TWAI_GENERAL_CONFIG_DEFAULT(
            CAN_TX, CAN_RX, TWAI_MODE_NORMAL);

    // Debit de communication : 125 kbit/s
    twai_timing_config_t t_config =
        TWAI_TIMING_CONFIG_125KBITS();

    // Accepter toutes les trames CAN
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

    // Demarrage du controleur CAN
    if (twai_start() != ESP_OK)
    {
        Serial.println("Erreur demarrage CAN");

        while (true)
        {
            delay(1000);
        }
    }

    Serial.println("==============================");
    Serial.println("ECU 1 : TEMPERATURE");
    Serial.println("Initialisation CAN : OK");
    Serial.println("Debit : 125 kbit/s");
    Serial.println("Periode : 10 secondes");
    Serial.println("==============================");
}

// ==========================================
// 3. Programme principal
// ==========================================

void loop()
{
    // Mesurer et envoyer toutes les 10 secondes
    if (premierEnvoi ||
        millis() - dernierEnvoi >= PERIODE)
    {
        premierEnvoi = false;
        dernierEnvoi = millis();

        // Lecture de la tension du LM35
        uint32_t tension =
            analogReadMilliVolts(LM35_PIN);

        // Conversion en temperature
        float temperature = tension / 10.0;

        // Conversion en entier pour le champ DATA
        int tempEntiere = (int)temperature;

        // Verifier que la valeur tient sur un octet
        if (tempEntiere >= 0 && tempEntiere <= 255)
        {
            Serial.println("------------------------------");

            Serial.print("Tension LM35 : ");
            Serial.print(tension);
            Serial.println(" mV");

            Serial.print("Temperature mesuree : ");
            Serial.print(temperature, 1);
            Serial.println(" C");

            // Preparation de la trame CAN
            twai_message_t message = {};

            message.identifier = ID_TEMPERATURE;
            message.extd = 0;
            message.rtr = 0;
            message.data_length_code = 1;

            message.data[0] = (uint8_t)tempEntiere;

            // Envoi de la trame CAN
            if (twai_transmit(
                &message,
                pdMS_TO_TICKS(100)) == ESP_OK)
            {
                Serial.println("[TX] Trame CAN mise en file");

                Serial.println("ID : 0x100");
                Serial.println("DLC : 1");

                Serial.print("DATA : 0x");
                Serial.println(message.data[0], HEX);

                Serial.print("Temperature transmise : ");
                Serial.print(tempEntiere);
                Serial.println(" C");
            }
            else
            {
                Serial.println("Erreur emission CAN");
            }
        }
        else
        {
            Serial.println("Temperature hors plage");
        }
    }

    // ======================================
    // 4. Reception du retour du groupe 2
    // ======================================

    twai_message_t retour;

    if (twai_receive(
        &retour, pdMS_TO_TICKS(100)) == ESP_OK)
    {
        if (!retour.extd &&
            !retour.rtr &&
            retour.identifier == ID_RETOUR &&
            retour.data_length_code == 1)
        {
            Serial.println("[RX] Retour du groupe 2");

            Serial.println("ID : 0x101");
            Serial.println("DLC : 1");

            Serial.print("DATA : 0x");
            Serial.println(retour.data[0], HEX);

            if (retour.data[0] == 1)
            {
                Serial.println("Ventilateur distant : ON");
                Serial.println("Communication CAN : OK");
            }
            else if (retour.data[0] == 0)
            {
                Serial.println("Ventilateur distant : OFF");
                Serial.println("Communication CAN : OK");
            }
            else
            {
                Serial.println("Retour d'etat invalide");
            }

            Serial.println("------------------------------");
        }
    }
}