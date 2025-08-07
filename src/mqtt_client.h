#ifndef MQTT_CLIENT_H
#define MQTT_CLIENT_H

void on_mqtt_message(const char *json);
void mqtt_client_start(const char *host, int port, const char *topic);
void publish_waterheater_temp(int temp);

#endif