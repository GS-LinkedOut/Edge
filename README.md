# Estação Inteligente de Bem-Estar para Home Office (EIBPR)

**Integrantes:**

* Artur Distrutti Santos — RM: 56319
* Alexandre Freitas Silva — RM: 566278
* Felipe Rodrigues Gomes Ribeiro — RM: 562482

---

## 📌 Descrição do Problema

Com o aumento do trabalho remoto, muitos profissionais passam longos períodos em ambientes inadequados, com má ventilação, pouca iluminação e temperatura desconfortável. Esses fatores afetam diretamente o bem-estar, a saúde e a produtividade.

---

## 💡 Solução Proposta

A *Estação Inteligente de Bem-Estar para Home Office* monitora os principais indicadores ambientais usando **ESP32**, fornecendo alertas e enviando dados em tempo real para a nuvem via **MQTT**.

### Sensores Utilizados

* **DHT22** – temperatura e umidade.
* **LDR** – monitoração de luminosidade.
* **LED indicador** – alerta visual.

### Funcionalidades

* Coleta contínua de temperatura, umidade e luminosidade.
* Lógica automática para detectar condições inadequadas.
* Publicação MQTT para dashboard ou automações externas.
* LED acende quando o ambiente está desconfortável.

---

## 🔌 Montagem no Wokwi

Componentes:

* ESP32 DevKit V1
* DHT22
* Módulo LDR (VCC / GND / AO)
* LED + resistor

Conexões principais:

* **DHT22 DATA → GPIO 15**
* **LDR AO → GPIO 34**
* **LED → GPIO 2 + resistor → GND**
* Alimentações em 3.3V e GND

Imagem de referência:
<img src="./ESP32.png" width="350">

---

## 🌐 Comunicação MQTT

A estação envia dados em JSON para o tópico:

```
homeoffice/telemetry
```

Exemplo de payload:

```json
{
  "temperature": 26.8,
  "humidity": 45,
  "light_level": 1820,
  "alert": false
}
```

Broker utilizado:

```
broker.hivemq.com
```

Porta padrão: **1883**

---

## ▶️ Como Executar

1. Abra o link público do Wokwi:
   https://wokwi.com/projects/448198071447870465
2. Carregue o código `.ino` no ESP32.
3. Abra o **Serial Monitor** para acompanhar as leituras.
4. Utilize Node-RED ou MQTT Explorer para visualizar os dados publicados.

---

## 📂 Estrutura do Repositório

```
/
├── README.md
├── estacao_eibpr.ino
└── imagens/
    └── circuito.png
```

---

## 🎥 Vídeo Explicativo

Demonstração em até 3 minutos incluindo:

* Problema
* Funcionamento da solução
* Mostruário no Wokwi
* Visualização MQTT

*(insira o link do vídeo após gravação)*

## ✔️ Impacto da Solução

A EIBPR contribui para:

* Melhorar o conforto térmico e visual durante o trabalho remoto.
* Aumentar a produtividade e a saúde ocupacional.
* Criar um ambiente automatizado conectado à IoT.

A solução é de baixo custo, expansível e facilmente integrável a plataformas de automação e BI.
