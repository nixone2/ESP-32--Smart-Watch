// Include all extra modules
#include "esp_camera.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

// DEFINED camera model for correct PINS
#define CAMERA_MODEL_WROVER_KIT
#include "camera_pins.h"


// WIFI settings must be configured depending on network available - IMPORTANT

// WiFi network credentials
const char* ssid = "Ethan Nixon’s iPhone";
const char* password = "lego2020";

// Server IP
const char* serverURL = "http://172.20.10.2:8080/classify";

// variables for image saving defined as global
uint8_t* capturedImage = NULL;   
size_t capturedImageLength = 0;    


// Start camera function for setup purposes
void startCamera() {
    camera_config_t config;
    
    // Settings from FREENOVE guide incorporated
    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer = LEDC_TIMER_0;
    config.pin_d0 = Y2_GPIO_NUM;
    config.pin_d1 = Y3_GPIO_NUM;
    config.pin_d2 = Y4_GPIO_NUM;
    config.pin_d3 = Y5_GPIO_NUM;
    config.pin_d4 = Y6_GPIO_NUM;
    config.pin_d5 = Y7_GPIO_NUM;
    config.pin_d6 = Y8_GPIO_NUM;
    config.pin_d7 = Y9_GPIO_NUM;
    config.pin_xclk = XCLK_GPIO_NUM;
    config.pin_pclk = PCLK_GPIO_NUM;
    config.pin_vsync = VSYNC_GPIO_NUM;
    config.pin_href = HREF_GPIO_NUM;
    config.pin_sccb_sda = SIOD_GPIO_NUM;
    config.pin_sccb_scl = SIOC_GPIO_NUM;
    config.pin_pwdn = PWDN_GPIO_NUM;
    config.pin_reset = RESET_GPIO_NUM;
    config.xclk_freq_hz = 20000000;
    config.pixel_format = PIXFORMAT_JPEG;
    config.frame_size = FRAMESIZE_QVGA;
    config.jpeg_quality = 12;
    config.fb_count = 1;
    
    if (esp_camera_init(&config) != ESP_OK) {
        Serial.println("Camera Init Failed");
        return;
    }
}

// Capturing images and storing it
void captureImage() {
    camera_fb_t* fb = esp_camera_fb_get();
    if (!fb) {
        
        // Testing feature
        Serial.println("Camera capture failed");
        return;
    }
    // Ensure images are not saved
    if (capturedImage != NULL) {
        free(capturedImage);
        capturedImage = NULL;
        capturedImageLength = 0;
    }
    
    // Recording the image data and length
    capturedImageLength = fb->len;
    capturedImage = (uint8_t*) malloc(capturedImageLength);
    if (capturedImage != NULL) {
        memcpy(capturedImage, fb->buf, capturedImageLength);
        
        // Testing purposes
        Serial.println("Image captured and stored");
    } else {
        
        // Testing purposes
        Serial.println("Memory allocation failed for image");
    }
    
    // Return buffer
    esp_camera_fb_return(fb);
}

// Function for sending image to server at specified wifi IP and PORT
void sendImageToServer() {
    if (capturedImage == NULL) {
        
        // Testing route
        Serial.println("No image captured to send.");
        return;
    }

    // Specific server IP
    HTTPClient http;
    http.begin(serverURL); 

    // Send as JPEG
    http.addHeader("Content-Type", "image/jpeg");  

    // Send image and record response and response code for testing 
    int httpResponseCode = http.POST(capturedImage, capturedImageLength);
    Serial.println("HTTP Response Code: " + String(httpResponseCode));  // Additional logging

    if (httpResponseCode > 0) {
      // Return responses
        String response = http.getString(); 
        Serial.println("Server Response: " + response);
    } else {

      // Check if commmunicable with server for testing
        Serial.println("Error sending image to server: " + String(httpResponseCode));
    }
    
    // End connection
    http.end(); 
}

// Initialize all in setup nothing in loop
void setup() {
    // Initalize wifi and recording in serial monitor
    Serial.begin(115200);
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        
        // Record . until connected
        Serial.print(".");
    }
    Serial.println("\nWiFi connected");
    Serial.println(WiFi.localIP());
    
    // Call all functions
    startCamera();  
    captureImage();  
    sendImageToServer();  
}

void loop() {
    // Loop is not used
}

