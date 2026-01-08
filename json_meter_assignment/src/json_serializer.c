#include "json_serializer.h"
#include <stdio.h>
#include <stdarg.h>

static int append(char *buf, size_t size, size_t *idx, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    int written = vsnprintf(buf + *idx, size - *idx, fmt, args);
    va_end(args);

    if (written < 0 || *idx + written >= size) {
        return JSON_ERROR_BUFFER_TOO_SMALL;
    }

    *idx += written;
    return JSON_OK;
}

int serialize_to_json(const GatewayData *g, char *out, size_t size) {
    if (!g || !out) return JSON_ERROR_INVALID_INPUT;

    size_t i = 0;
    int r;

    r = append(out, size, &i, "[{");
    if (r) return r;

    r = append(out, size, &i,
        "\"gatewayId\":\"%s\","
        "\"date\":\"%s\","
        "\"deviceType\":\"%s\","
        "\"interval_minutes\":%d,"
        "\"total_readings\":%d,"
        "\"values\":{"
        "\"device_count\":%zu,"
        "\"readings\":[",
        g->gatewayId,
        g->date,
        g->deviceType,
        g->interval_minutes,
        g->total_readings,
        g->device_count);
    if (r) return r;

    for (size_t d = 0; d < g->device_count; d++) {
        DeviceReading *dr = &g->readings[d];

        r = append(out, size, &i,
            "{"
            "\"media\":\"%s\","
            "\"meter\":\"%s\","
            "\"deviceId\":\"%s\","
            "\"unit\":\"%s\","
            "\"data\":[",
            dr->media,
            dr->meter,
            dr->deviceId,
            dr->unit);
        if (r) return r;

        for (size_t p = 0; p < dr->data_count; p++) {
            DataPoint *dp = &dr->data[p];

            r = append(out, size, &i,
                "{"
                "\"timestamp\":\"%s\","
                "\"meter_datetime\":\"%s\","
                "\"total_m3\":%.3f,"
                "\"status\":\"%s\""
                "}%s",
                dp->timestamp,
                dp->meter_datetime,
                dp->total_m3,
                dp->status,
                (p + 1 < dr->data_count) ? "," : "");
            if (r) return r;
        }

        r = append(out, size, &i,
            "]}"
            "%s",
            (d + 1 < g->device_count) ? "," : "");
        if (r) return r;
    }

    r = append(out, size, &i, "]}}]");
    return r;
}
