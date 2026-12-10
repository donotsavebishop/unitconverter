using System;
using System.Linq;
using System.Collections.Generic;
using Avalonia;
using Avalonia.Controls;
using Avalonia.Controls.Primitives;
using Avalonia.Input;
using Avalonia.Input.Platform;
using Avalonia.Interactivity;
using Avalonia.VisualTree;
using Avalonia.Platform;

namespace unitconverter_cs_avalonia;

public partial class MainWindow : Window
{
    public MainWindow()
    {
        InitializeComponent();

        var categories = Converter.GetCategories();
        MeasurementCombo.ItemsSource = categories;
        MeasurementCombo.SelectedIndex = 0;
    }

    private void OnWindowPointerPressed(object? sender, PointerPressedEventArgs e)
    {
        if (!e.GetCurrentPoint(this).Properties.IsLeftButtonPressed)
        {
            return;
        }

        if (e.Source is Visual visual)
        {
            bool clickedControl = visual.GetSelfAndVisualAncestors().Any(v => v is ComboBox || v is Button || v is TextBox);

            if (clickedControl)
            {
                return;
            }
        }

        BeginMoveDrag(e);
	}

    private void OnCloseClicked(object? sender, RoutedEventArgs e)
    {
        Close();
    }

    private void OnAmountTextChanged(object? sender, TextChangedEventArgs e)
    {
        UpdateConversion();
    }

    private async void OnCopyResultClicked(object? sender, RoutedEventArgs e)
    {
        //if (Clipboard is not null && CopyResultButton.Content is string text)
        //{
        //    await Clipboard.SetTextAsync(text);
        //}
    }

    private void OnMeasurementChanged(object? sender, SelectionChangedEventArgs e)
    {
        if (MeasurementCombo.SelectedItem is not string measurement)
            return;

        List<string> units = Converter.GetUnits(measurement);
        Unit0Combo.ItemsSource = units;
        Unit1Combo.ItemsSource = units;

        if (units.Count > 0)
        {
            Unit0Combo.SelectedIndex = 0;
            Unit1Combo.SelectedIndex = units.Count > 1 ? 1 : 0;
        }

        UpdateConversion();
    }

    private void OnUnitChanged(object? sender, SelectionChangedEventArgs e)
    {
        UpdateConversion();
    }

    private void OnAmountChange(object? sender, TextChangedEventArgs e)
    {
        UpdateConversion();
    }

    private void UpdateConversion()
    {
        if (MeasurementCombo.SelectedItem is not string measurement ||
            Unit0Combo.SelectedItem is not string unit_0 ||
            Unit1Combo.SelectedItem is not string unit_1)
        {
            return;
        }

        if (double.TryParse(Amount0Input.Text, out double amount_0))
        {
            double amount_1 = Converter.ConvertValue(measurement, unit_0, unit_1, amount_0);
            Amount1Output.Content = amount_1.ToString("G15");
        }
    }
}