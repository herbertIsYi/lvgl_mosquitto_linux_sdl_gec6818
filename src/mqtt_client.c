#include<stdio.h>
#include<mosquitto.h>
#include "cJSON.h"
#include "layer.h"
#include "mqtt_client.h"

struct mosquitto *pub_obj;
cJSON *item;

static void on_message(struct mosquitto *mosq, void *userdata, const struct mosquitto_message *msg);

void on_mqtt_message(const char *json)
{
    cJSON *root = cJSON_Parse(json);
    if (root == NULL){
        perror("error:");
        return; // JSON格式错误，退出
    }
        
    //依次解析这四个对象所输入的四个key/value
    // 灯
    item = cJSON_GetObjectItem(root, "light");
    if(item && cJSON_IsString(item))
        light_state = (strcmp(item->valuestring, "on") == 0);

    // 风扇
    item = cJSON_GetObjectItem(root, "fan");
    if(item && cJSON_IsString(item))
        fan_state = (strcmp(item->valuestring, "on") == 0);

    // 空调
    item = cJSON_GetObjectItem(root, "air");
    if(item && cJSON_IsString(item))
        air_state = (strcmp(item->valuestring, "on") == 0);

    // 热水器
    item = cJSON_GetObjectItem(root, "waterheater");
    if(item && cJSON_IsString(item))
        waterheater_state = (strcmp(item->valuestring, "on") == 0);

    
    //解析滑动条
    item = cJSON_GetObjectItem(root, "waterheater_temp");
    if(item && cJSON_IsNumber(item)) {
        lv_slider_set_value(slider_waterheater, item->valuedouble, LV_ANIM_OFF);
        // 可选：同步滑块上温度显示
        static char buf[16];
        snprintf(buf, sizeof(buf), "%d℃", (int)item->valuedouble);
        lv_obj_t *label = lv_obj_get_child(slider_waterheater, 0);
        lv_label_set_text(label, buf);
    }

    cJSON_Delete(root); // 释放内存
    refresh_labels();   // 刷新UI
}


// MQTT 回调：收到消息时调用
static void on_message(struct mosquitto *mosq, void *userdata, const struct mosquitto_message *msg)
{
    if(msg->payload && msg->payloadlen > 0) {
        // 假设消息内容是 JSON 字符串
        on_mqtt_message((const char*)msg->payload);
    }
}

// MQTT 客户端初始化并订阅
void mqtt_client_start(const char *host, int port, const char *topic)
{
    mosquitto_lib_init();
    pub_obj = mosquitto_new(NULL, true, NULL);

    if(pub_obj == NULL) {
        printf("创建客户端失败!\n");
        return;
    }

    mosquitto_message_callback_set(pub_obj, on_message);

    if(mosquitto_connect(pub_obj, host, port, 60) != MOSQ_ERR_SUCCESS) {
        printf("连接服务器失败!\n");
        mosquitto_destroy(pub_obj);
        return;
    }
    else
    {
        printf("打开服务器成功!\n");
    }


    mosquitto_subscribe(pub_obj, NULL, topic, 0);
    // 启动事件处理线程
    mosquitto_loop_start(pub_obj);

    // 退出时(可选)
    // mosquitto_loop_stop(pub_obj, true);
    // mosquitto_destroy(pub_obj);
    // mosquitto_lib_cleanup();
}

void publish_waterheater_temp(int temp)
{
    // 构造JSON
    cJSON *root = cJSON_CreateObject();
    cJSON_AddNumberToObject(root, "waterheater_temp", temp);

    char *json_str = cJSON_PrintUnformatted(root);

    // 发送到指定的主题
    mosquitto_publish(pub_obj, NULL, "topic", strlen(json_str), json_str, 0, false);

    free(json_str);
    cJSON_Delete(root);
}