#include <stdio.h>
#include "json_serializer.h"

int main(void) {
    DataPoint dp = {
        "1970-01-01 00:00",
        "1970-01-01 00:00",
        107.752f,
        "OK"
    };

    DeviceReading dr = {
        "water",
        "waterstarm",
        "stromleser_50898527",
        "m3",
        &dp,
        1
    };

    GatewayData gw = {
        "gateway_1234",
        "1970-01-01",
        "stromleser",
        15,
        1,
        &dr,
        1
    };

    char json[1024];

    int result = serialize_to_json(&gw, json, sizeof(json));

    if (result == JSON_OK) {
        printf("%s\n", json);
    } else {
        printf("Serialization failed: %d\n", result);
    }

    return 0;
}
