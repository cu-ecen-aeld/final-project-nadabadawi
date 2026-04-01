#include "http_client.h"
#include <curl/curl.h>
#include <iostream>

bool send_http(const std::string& payload) {
    CURL* curl = curl_easy_init();
    if (!curl) {
        std::cout << "CURL init failed\n";
        return false;
    }

    curl_easy_setopt(curl, CURLOPT_URL, "http://10.0.2.2:5000/data");
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payload.c_str());

    struct curl_slist* headers = NULL;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    CURLcode res = curl_easy_perform(curl);

    if (res != CURLE_OK) {
        std::cout << "HTTP failed: " << curl_easy_strerror(res) << "\n";
    } else {
        std::cout << "HTTP success\n";
    }

    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);

    return (res == CURLE_OK);
}