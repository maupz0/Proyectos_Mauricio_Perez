classdef adm < matlab.apps.AppBase

    % Properties that correspond to app components
    properties (Access = public)
        UIFigure  matlab.ui.Figure
        Tachometer  matlab.ui.control.Tachometer
        TachometerLabel  matlab.ui.control.Label
    end

    % Callbacks that handle component events
    methods (Access = private)

        % Code that executes after component creation
        function startupFcn(app)
            app.Tachometer.Value = 90;
        end
    end

    % Component initialization
    methods (Access = private)

        % Create UIFigure and components
        function createComponents(app)

            % Create UIFigure and hide until all components are created
            app.UIFigure = uifigure('visible', 'off');
            app.UIFigure.Position = [100 400 400 480];
            app.UIFigure.Name = 'MATLAB App';

            % Create TachometerLabel
            app.TachometerLabel = uilabel(app.UIFigure);
            app.TachometerLabel.HorizontalAlignment = 'center';
            app.TachometerLabel.Position = [165 413 70 25];
            app.TachometerLabel.Text = 'Tacómetro';

            % Create Tachometer
            app.Tachometer = uitachometer(app.UIFigure);
            app.Tachometer.Position = [165 197 70 217];

            % Show the figure after all components are created
            app.UIFigure.Visible = 'on';
        end
    end

    % App creation and deletion
    methods (Access = public)

        % Construct app
        function app = adm

            % Create UIFigure and components
            createComponents(app)

            % Register the app with App Designer
            registerApp(app, app.UIFigure)

            % Execute the startup function
            runStartupFcn(app, @startupFcn)

            if nargout == 0
                clear app
            end
        end

        % Code that executes before app deletion
        function delete(app)

            % Delete UIFigure when app is deleted
            delete(app.UIFigure)
        end
    end
end