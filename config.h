#ifndef CONFIG_H
#define CONFIG_H

#include <pthread.h>
#include <stddef.h>

/* --- MQTT & System Configuration --- */
#define MQTT_HOST "homeassistant.local"
#define MQTT_PORT 1883
#define MQTT_USER "mqtt_user"
#define MQTT_PASS "mqtt_password"
#define FONT_PATH "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"

typedef enum {
    SOURCE_NON = 0,
    SOURCE_MPV,
    SOURCE_BT
} AudioSource;

typedef struct {
    char title[256];
    char artist[256];
    char status[32];
    char room[64];
    AudioSource source;
    unsigned char *img_buf;
    size_t img_size;
    int dirty;
    pthread_mutex_t lock;
} AppState;

extern AppState g_state;

#endif /* CONFIG_H */
