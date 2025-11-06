value = app.SW.Value;

if value == "On"
    app.LED.Enable ="on";
    SP = "COM3";
    UNO = serialport(SP, 9600);
    
    configureTerminator(UNO, "LF");
    flush(UNO);
    
    while app.SW.Value == "On"
        data = readline(UNO);
        sepData = split(data, ',');
        
        % Presión
        runTime = sepData(1);
        runTime_int = str2double(runTime);
        app.PresionhPaGauge.Value = runTime_int;
        app.READEditField.Value = runTime;
        
        % Humedad
        runTime2 = sepData(2);
        runTime_int2 = str2double(runTime2);
        app.HumedadGauge.Value = runTime_int2;
        app.READ_HEditField.Value = runTime2;
        
        % Nivel
        runTime3 = sepData(3);
        runTime_int3 = str2double(runTime3);
        app.NivelGauge.Value = runTime_int3;
        app.READ_NEditField.Value = runTime3;
    end
    
    app.LED.Enable = "off";
    clear UNO;
else
    app.LED.Enable = "off";
    clear UNO;
end