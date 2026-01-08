#ifndef JSON_SERIALIZER_H
#define JSON_SERIALIZER_H

#include <stddef.h>

#define JSON_OK 0
#define JSON_ERROR_BUFFER_TOO_SMALL -1
#define JSON_ERROR_INVALID_INPUT   -2

typedef struct {
    const char *timestamp;
    const char *meter_datetime;
    float total_m3;
    const char *status;
} DataPoint;

typedef struct {
    const char *media;
    const char *meter;
    const char *deviceId;
    const char *unit;
    DataPoint *data;
    size_t data_count;
} DeviceReading;

typedef struct {
    const char *gatewayId;
    const char *date;
    const char *deviceType;
    int interval_minutes;
    int total_readings;
    DeviceReading *readings;
    size_t device_count;
} GatewayData;

int serialize_to_json(const GatewayData *input,
                      char *output,
                      size_t buffer_size);

#endif
