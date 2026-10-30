#include <Arduino.h>
#include <BluetoothSerial.h>
#include <ArduinoJson.h>
#include <Bounce2.h>
uint8_t endSlave[] = {0xF4, 0x65, 0x0B, 0x54, 0x70, 0x12};
bool mostrar = true;

BluetoothSerial BT;

void setup()
{
  Serial.begin(115200);
  Serial.setTimeout(5000);

  JsonDocument doc;

  if (BT.begin("BTSlaveKaua"))
  {
    Serial.println("Bluetooth Slave iniciado com sucesso! Aguardando conexão");
    Serial.print("Endereço MAC do Bluetooth: ");
    Serial.println(BT.getBtAddressString());
  }
  else
  {
    Serial.println("Erro ao iniciar o Bluetooth Slave");
  }
}

void loop()
{
  // como deserializar o pacote
  if (BT.available())
  {
    JsonDocument doc;

    DeserializationError erro = deserializeJson(doc, BT); // deserializeJson(doc,mensagem); = responsavel por deserializar o pacote

    if (erro)
    {
      Serial.println("erro ao tentar interpretar o JSON");
    }
    else
    {
      String nome = doc["nome"];
      int idade = doc["idade"];
      bool habilitado = doc["habilitado"];
      if (mostrar && nome.length() > 0)
      {
        Serial.print("usuario: ");
        Serial.println(nome);

        Serial.print("idade: ");
        Serial.println(idade);

        Serial.print("habilitado: ");
        Serial.println(habilitado);

        mostrar = false;
      }
    }
  }
}