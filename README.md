# 🌬️ Sentinela do Ar AI

### Sistema AIoT de Monitoramento Ambiental com Inteligência Artificial Preditiva

**Instituto Federal de São Paulo — IFSP Campus Catanduva**  
Pós-Graduação em Internet das Coisas (IoT)  
Projeto Integrador — Time 03 — 2026

---

## 1. Sobre o projeto

O Sentinela do Ar AI é um sistema experimental de monitoramento ambiental que integra Internet das Coisas (IoT), computação em nuvem, banco de dados e inteligência artificial.

O sistema realiza a coleta de temperatura, umidade relativa e sinal analógico do sensor MQ-135, transmitindo os dados via MQTT para uma infraestrutura hospedada na Amazon Web Services (AWS).

Um modelo de aprendizado de máquina Random Forest realiza previsões experimentais do sinal do MQ-135 com horizonte de 60 segundos.

## 2. Objetivos

- Monitorar variáveis ambientais em tempo real.
- Transmitir dados utilizando o protocolo MQTT.
- Armazenar dados históricos em banco MySQL.
- Disponibilizar indicadores e gráficos em dashboard web.
- Implementar inteligência artificial preditiva.
- Avaliar a viabilidade de uma arquitetura AIoT integrada.

## 3. Arquitetura do sistema

```mermaid
flowchart TD
    A[DHT22] --> C[ESP32-S3]
    B[MQ-135] --> C
    C -->|Wi-Fi / MQTT| D[Mosquitto - AWS EC2]
    D --> E[Node-RED]
    E --> F[MySQL]
    E --> G[Dashboard 2.0]
    F --> H[Treinamento Random Forest]
    H --> I[Modelo treinado]
    I --> J[Python - Inferência]
    D --> J
    J -->|MQTT - Previsão| D
    D -->|Previsão 60 segundos| E
```

## 4. Tecnologias utilizadas

| Camada | Tecnologia |
|---|---|
| Microcontrolador | ESP32-S3 |
| Sensores | DHT22 e MQ-135 |
| Firmware | C/C++ e Arduino IDE |
| Comunicação | Wi-Fi e MQTT |
| Broker | Eclipse Mosquitto |
| Cloud Computing | AWS EC2 |
| Sistema operacional | Ubuntu 24.04 |
| Integração | Node-RED |
| Banco de dados | MySQL |
| Interface | FlowFuse Dashboard 2.0 |
| Inteligência artificial | Python e Scikit-learn |
| Modelo preditivo | Random Forest Regressor |
| Versionamento | GitHub |

## 5. Hardware e pinagem

| Componente | Conexão |
|---|---|
| DHT22 - DATA | GPIO 4 |
| MQ-135 - AO | GPIO 5 via divisor resistivo |
| MQ-135 - VCC | Fonte externa de 5 V |
| GND | Terra comum |

O circuito do MQ-135 utiliza um divisor resistivo para adequação da tensão ao ESP32-S3 e capacitores para filtragem do sinal analógico.

A resolução configurada do ADC é de 12 bits.

## 6. Aquisição e transmissão de dados

Intervalo nominal de amostragem: 5 segundos.

| Período | Registros previstos |
|---|---:|
| Minuto | 12 |
| Hora | 720 |
| Dia | 17.280 |
| Semana | 120.960 |
| 30 dias | 518.400 |

Os volumes apresentados são estimativas teóricas considerando operação contínua sem interrupções.

### Tópicos MQTT

| Tópico | Finalidade |
|---|---|
| sentinela/sensores | Telemetria real do ESP32-S3 |
| sentinela/previsao | Resultados da inteligência artificial |

### Exemplo de telemetria real

```json
{
  "dispositivo": "ESP32-S3",
  "origem": "real",
  "temperatura": 28.80,
  "umidade": 73.80,
  "mq135_adc": 79,
  "tensao_gpio": 0.068,
  "tensao_ao": 0.220
}
```

## 7. Inteligência artificial

O modelo Random Forest Regressor foi desenvolvido para estimar o comportamento futuro do sinal analógico do MQ-135.

### Configuração experimental

- Dataset inicial: 695 registros reais.
- Amostras de treinamento: 437.
- Amostras de teste: 113.
- Horizonte de previsão: 60 segundos.
- Janela móvel: 12 leituras.
- Variáveis: temperatura, umidade, ADC atual, ADC anterior e média móvel.

### Resultados preliminares

| Métrica | Random Forest | Baseline de persistência |
|---|---:|---:|
| MAE | 8.8761 | 6.1770 |
| RMSE | 11.6224 | 9.4906 |

O modelo demonstrou viabilidade funcional de integração, mas ainda não superou o baseline de persistência.

Os resultados são experimentais e indicam a necessidade de ampliar o dataset e aperfeiçoar o treinamento e a validação temporal.

## 8. Dashboard

O dashboard apresenta:

- Temperatura em tempo real.
- Umidade relativa do ar.
- Sinal analógico do MQ-135.
- Previsão experimental para 60 segundos.
- Histórico gráfico das variáveis ambientais.

A interface pode ser acessada por navegadores em computadores e dispositivos móveis durante a disponibilidade da infraestrutura de demonstração.

## 9. Instalação e reprodução

### Firmware

1. Instalar o Arduino IDE.
2. Instalar o suporte às placas ESP32.
3. Selecionar ESP32S3 Dev Module.
4. Instalar as bibliotecas utilizadas pelo firmware.
5. Configurar a rede Wi-Fi e o endereço do broker MQTT.
6. Compilar e gravar o firmware.
7. Abrir o monitor serial em 115200 baud.

### Infraestrutura em nuvem

- Provisionar uma instância Linux na AWS EC2.
- Instalar e configurar o Mosquitto.
- Instalar Node.js e Node-RED.
- Instalar FlowFuse Dashboard 2.0.
- Instalar e configurar o MySQL.
- Configurar os fluxos MQTT, armazenamento e visualização.

### Ambiente Python

```bash
python3 -m venv venv
source venv/bin/activate
pip install pandas numpy scikit-learn mysql-connector-python joblib paho-mqtt
```

### Treinamento

```bash
python treinar_modelo.py
```

### Inferência em tempo real

```bash
python prever_tempo_real.py
```

A execução depende dos scripts originais, da configuração do banco de dados e do broker MQTT.

## 10. Estrutura prevista do repositório

```text
Sentinela-do-Ar-AI/
├── README.md
├── .gitignore
├── firmware/
├── inteligencia-artificial/
├── node-red/
├── database/
├── docs/
└── evidencias/
```

## 11. Documentação acadêmica

- Arquitetura, Pinagem e Documentação Técnica.
- Manual de Uso.
- Relatório Técnico.
- Evidências de funcionamento.
- Documentação do desenvolvimento do projeto.

## 12. Segurança e limitações

O Sentinela do Ar AI é um protótipo acadêmico experimental.

- O MQ-135 não foi calibrado para fornecer concentrações certificadas em ppm.
- Os valores ADC não representam diretamente índices oficiais de qualidade do ar.
- O sistema não substitui equipamentos certificados de segurança ambiental.
- A inteligência artificial ainda necessita de validação adicional.
- A infraestrutura de demonstração requer reforço de autenticação e criptografia antes de uma implantação em produção.
- Credenciais, senhas e chaves privadas não devem ser publicadas neste repositório.

## 13. Trabalhos futuros

- Ampliação do dataset real.
- Calibração dos sensores.
- Aperfeiçoamento dos modelos preditivos.
- Comparação entre algoritmos de aprendizado de máquina.
- Automação do serviço de inferência.
- Implementação de mecanismos adicionais de segurança.
- Avaliação de estabilidade em operação prolongada.

## 14. Conclusão

O projeto demonstrou a integração funcional entre dispositivos embarcados, comunicação MQTT, computação em nuvem, armazenamento de dados, visualização em tempo real e inteligência artificial.

A arquitetura desenvolvida estabelece uma base experimental para pesquisas e aplicações futuras em monitoramento ambiental utilizando AIoT.

---

**Sentinela do Ar AI — IFSP Catanduva — 2026**

Internet das Coisas • Cloud Computing • Big Data • Inteligência Artificial
