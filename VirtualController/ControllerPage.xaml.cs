using CommunityToolkit.Mvvm.ComponentModel;
using Microsoft.UI.Xaml.Controls;

namespace VirtualController
{
    public sealed partial class ControllerPage : Page
    {
        public ControllerPage()
        {
            InitializeComponent();
            this.DataContext = this.ViewModel;
            this.ViewModel.OpenController(@"C:\Users\cmfra\OneDrive\Desktop\bldDesktop\hitbox.svg");
        }

        public MainPageViewModel ViewModel { get; } = new MainPageViewModel();
    }
}
