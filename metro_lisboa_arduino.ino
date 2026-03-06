#include <ArduinoJson.h>
#include <WiFiSSLClient.h>

// Substitua com suas credenciais de rede
const char* ssid = "Teste";
const char* password = "12345678";

// URL do servidor que você deseja acessar
const char* server = "app.metrolisboa.pt";
const char* endpoint = "/status/getLinhas.php";

WiFiSSLClient client;

void setup() {
  // Inicia a comunicação serial
  Serial.begin(9600);

  // Conecta ao Wi-Fi
  connectToWiFi();
}

void loop() {
  // Verifica o status do Wi-Fi antes de tentar conectar ao servidor
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi desconectado. Tentando reconectar...");
    connectToWiFi();
  }

  // Tenta conectar ao servidor
  if (client.connect(server, 443)) { // Porta 443 para HTTPS
    // Envia a requisição HTTP GET
    client.print("GET ");
    client.print(endpoint);
    client.println(" HTTP/1.1");
    client.print("Host: ");
    client.println(server);
    client.println("Connection: close");
    client.println();

    // Aguarda a resposta do servidor
    unsigned long timeout = millis();
    while (client.connected() && millis() - timeout < 20000) { // Timeout de 20 segundos
      if (client.available()) {
        String response = client.readString();
        processJsonResponse(response);
        break;
      }
      delay(100); 
    }

    
  } else {
    Serial.println("Falha ao conectar ao servidor.");
  }

  delay(6000);// 60 segundos
}

void connectToWiFi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nConectado ao Wi-Fi");
}

void processJsonResponse(String json) {
  int jsonStart = json.indexOf('{');
  if (jsonStart == -1) {
    Serial.println("JSON inválido");
    return;
  }
  String jsonData = json.substring(jsonStart);

  StaticJsonDocument<512> doc; //buffer size!! = 512 

  DeserializationError error = deserializeJson(doc, jsonData);
  if (error) {
    Serial.print("Erro ao processar JSON: ");
    Serial.println(error.c_str());
    return;
  }
  //REsposta JSON
  JsonObject resposta = doc["resposta"];
  const char* amarela = resposta["amarela"];
  const char* azul = resposta["azul"];
  const char* verde = resposta["verde"];
  const char* vermelha = resposta["vermelha"];

  // estado da linha
  Serial.println("Status do Metro:");
  printLineStatus("Amarela", amarela);
  printLineStatus("Azul", azul);
  printLineStatus("Verde", verde);
  printLineStatus("Vermelha", vermelha);
}

void printLineStatus(const char* line, const char* status) {
  while (*status == ' ') status++;
  Serial.print("Linha ");
  Serial.print(line);
  Serial.print(": ");
  if (strncmp(status, "Ok", 2) == 0) {
    Serial.println("Operacional");
  } else {
    Serial.println("Não Operacional");
  }
}
  } else {
    Serial.println("Não Operacional");
  }
}