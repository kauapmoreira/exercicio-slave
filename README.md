# 📡 ESP32 Slave — Recepção e Desserialização de JSON via Bluetooth

Firmware desenvolvido em C++ para **ESP32** atuando como **Bluetooth Slave (SPP)**. O dispositivo aguarda a conexão de um Master, recebe pacotes em formato **JSON** diretamente pelo fluxo Bluetooth, faz a desserialização com `ArduinoJson` e exibe os dados estruturados no Monitor Serial.

## ✨ Funcionalidades

- **Modo Bluetooth Slave:** Inicia o ESP32 com o nome `BTSlaveKaua` e exibe automaticamente seu próprio endereço MAC no Monitor Serial para facilitar o pareamento com o Master.
- **Desserialização direta do stream:** Lê e interpreta o JSON recebido diretamente de `BT` usando `deserializeJson(doc, BT)`, com tratamento de erro caso o pacote chegue corrompido.
- **Extração tipada de dados:** Converte os campos do JSON para tipos nativos (`String`, `int` e `bool`).
- **Controle de exibição:** Evita repetição no Monitor Serial imprimindo os dados apenas uma vez após o recebimento de um payload válido.

## 🛠️ Hardware Utilizado

- 1x **ESP32**

## 📚 Bibliotecas Necessárias

- `ArduinoJson`
- `BluetoothSerial` (nativa do core ESP32)

## 📦 Formato do JSON Esperado

O Slave espera receber via Bluetooth um objeto JSON com a seguinte estrutura:

```json
{
  "nome": "Kaua",
  "idade": 17,
  "habilitado": true
}
