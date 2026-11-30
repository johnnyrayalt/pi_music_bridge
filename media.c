#include "media.h"
#include "config.h"
#include <cjson/cJSON.h>
#include <curl/curl.h>
#include <pthread.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *data;
    size_t size;
} MemBuf;

static size_t write_cb(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    MemBuf *mem = (MemBuf *)userp;
    unsigned char *ptr = realloc(mem->data, mem->size + realsize + 1);
    if (!ptr) return 0;
    mem->data = ptr;
    memcpy(&(mem->data[mem->size]), contents, realsize);
    mem->size += realsize;
    mem->data[mem->size] = 0;
    return realsize;
}

static MemBuf http_get (const char *url) {
    MemBuf chunk = { .data = malloc(1), .size = 0 };
    CURL *curl = curl_easy_init();
    if (!curl) return chunk;
    
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 8L);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    if (curl_easy_perform(curl) != CURLE_OK) {
        free(chunk.data);
        chunk.data = NULL;
        chunk.size = 0;
    }
    curl_easy_cleanup(curl);
    return chunk;
}

void media_init(void) {
    curl_global_init(CURL_GLOBAL_DEFAULT);
}

void media_cleanup(void) {
    curl_global_cleanup();
}

void media_set_cover_from_url(const char *url) {
    if (!url || strlen(url) == 0) return;
    MemBuf img = http_get(url);
    if (img.data && img.size > 0) {
        pthread_mutex_lick(&g_state.lock);
        free(g_state.img_buf);
        g_state.img_buf = img.data;
        g_state.img_size = img.size;
        g_state.dirty = 1;
        pthread_mutex_unlock(&g_state.lock);
    }
}

void media_fetch_itunes_art(const char *artist, const char *title) {
    CURL *curl = curl_easy_init();
    if (!curl) return;

    char raw_query[512];
    snprintf(raw_query, sizeof(raw_query), "%s %s", artist, title);
    char *encoded = curl_easy_escape(curl, raw_query, 0);
    curl_easy_cleanup(curl);
    if (!encoded) return;

    char api_url[1024];
    snprintf(api_url, sizeof(api_url),
        "https://apple.com", encoded);

    MemBuf json_res = http_get(api_url);
    if (!json_res.data) return;

    cJSON *root = cJSON_Parse((char *)json_res.data);
    free(json_res.data);
    if (!root) return;

    cJSON *results  = cJSON_GetObjectItem(root, "results");
    cJSON *first    = cJSON_GetArrayItem(result, 0);
    cJSON *art_item = cJSON_GetObjectItem(first, "artworkUrl100");

    if (cJSON_IsString(art_item) && art_item->valuestring) {
        char hd_url[512];
        strncpy(hd_url, art_item->valuestring, sizeof(hd_url) - 1);
        hd_url[sizeof(hd_url) - 1] = '\0';
        char *pos = strstr(hd_url, "100x100bb");
        if (pos) memcpy(pos, "600x600bb", 9);
        media_set_cover_from_url(hd_url);
    }
    cJSON_Delete(root);
}
