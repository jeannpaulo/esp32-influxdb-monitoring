# esp32-influxdb-monitoring

Sistema de monitoramento térmico em tempo real desenvolvido para ambientes críticos (Data Centers e Câmaras Frias). O projeto utiliza hardware ESP32 para coleta de dados e a stack InfluxDB + Grafana para persistência, visualização e alertas inteligentes via Telegram.

Tecnologias Utilizadas:

Hardware: ESP32, Sensor DS18B20.

Linguagem: C++ (Arduino IDE).

Banco de Dados: InfluxDB 2.8 (Time Series Database).

Visualização: Grafana com consultas em Flux Language.

Alertas: Telegram Bot API.

Funcionalidades:

Leitura de temperatura com precisão decimal a cada 15 segundos.

Envio de dados via HTTP POST (Line Protocol).

Dashboard interativo com histórico e médias.

Alerta de Segurança: Notificação automática no Telegram caso a temperatura ultrapasse 27°C.

Alerta de Heartbeat: Notificação caso o dispositivo perca conexão por mais de 5 minutos.

![Dashboard_grafana](/images/dashboard_grafana.png)

🛠️ Como utilizar
Firmware: Clone o repositório e configure as credenciais de Wi-Fi e token do InfluxDB no código.

Infraestrutura: Certifique-se de que o InfluxDB está rodando e com o bucket temperatura criado.

Dashboard: Importe o template no Grafana e configure o Data Source para o seu servidor.

### 📊 Consulta Data (Flux Language)

Abaixo, a lógica utilizada no Grafana para extrair os dados brutos do InfluxDB e transformá-los em informação visual:

```flux
from(bucket: "temperatura")
  |> range(start: v.timeRangeStart, stop: v.timeRangeStop)
  |> filter(fn: (r) => r["_measurement"] == "temperatura")
  |> filter(fn: (r) => r["_field"] == "valor")
  |> filter(fn: (r) => r["local"] == "cpd")
  |> aggregateWindow(every: v.windowPeriod, fn: last, createEmpty: false)
  |> yield(name: "temperatura_cpd")```

_______

  ### 📸 Galeria do Projeto

| Hardware (ESP32 + Sensor) | Montagem na Protoboard | Alerta Recebido (Telegram) |
| :---: | :---: | :---: |
| <img src="images/foto_esp32_1.jpg" width="250"> | <img src="images/foto_esp32_2.jpg" width="250"> | <img src="images/print_alerta_telegram.jpg" width="200"> |