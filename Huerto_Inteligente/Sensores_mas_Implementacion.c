void loop() {
    static unsigned long lastSampleTime = 0;
    
    if (micros() - lastSampleTime >= sampleInterval) {
        // Obtener datos del sensor barométrico
        sensors_event_t event;
        bmp.getEvent(&event);
        float pressure = 0.0;
        
        if (event.pressure) {
            pressure = event.pressure; // Presión en hPa
        }
        
        int nivelValue = analogRead(pinNivel);
        float nivelVoltage = nivelValue * (5.0 / 1023.0);
        float nivelPercentage = nivelVoltage * 20.0;
        
        // Leer el sensor de humedad
        int humedadValue = analogRead(pinHumedad);
        float humedadVoltage = humedadValue * (5.0 / 1023.0);
        float humedadRaw = humedadVoltage * 20.0;
        float humedadPercentage = (humedadRaw - 10.7) / (96.2 - 10.7) * 100;
        
        if (humedadPercentage < 0) humedadPercentage = 0;
        if (humedadPercentage > 100) humedadPercentage = 100;
        
        lastSampleTime = micros();
        
        // Imprimir resultados en el monitor serie
        Serial.print(pressure, 1);    // Presión (hPa)
        Serial.print(",");
        Serial.print(humedadPercentage, 1); // Humedad (%)
        Serial.print(",");
        Serial.println(nivelPercentage, 1); // Nivel (%)
    }
}