using Microsoft.UI.Xaml;
using System;
using Windows.Graphics;
using Windows.Graphics.Display;

namespace VirtualController
{
    public sealed partial class MainWindow : Window
    {
        static bool controllerOnly = false;
        public MainWindow()
        {
            InitializeComponent();

            if (controllerOnly)
            {
                var page = new ControllerPage();
                this.Content = page;

                var controllerDisplay = page.ViewModel.Controller;
                if (controllerDisplay == null)
                {
                    throw new InvalidOperationException();
                }

                // WinUI doesn't have ResizeToFit so we need to resize the window manually accounting for DPI
                var displayInfo = DisplayInformationInterop.GetForWindow((nint)this.AppWindow.Id.Value);
                var windowSize = new SizeInt32(
                    (int)(controllerDisplay.CanvasWidth * displayInfo.RawPixelsPerViewPixel),
                    (int)(controllerDisplay.CanvasHeight * displayInfo.RawPixelsPerViewPixel));
                this.AppWindow.ResizeClient(windowSize);
            }
            else
            {
                this.Content = new MainPage(this);
            }
        }
    }
}
