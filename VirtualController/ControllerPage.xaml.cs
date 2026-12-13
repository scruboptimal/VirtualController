using CommunityToolkit.Mvvm.ComponentModel;
using Microsoft.UI.Xaml.Controls;
using System.IO;

namespace VirtualController
{
    public sealed partial class ControllerPage : Page
    {
        public ControllerPage()
        {
            InitializeComponent();
            this.DataContext = this.ViewModel;

            string assetPath = Path.Combine(Windows.ApplicationModel.Package.Current.InstalledPath, "Assets");
            this.ViewModel.OpenController(Path.Combine(assetPath, @"hitbox.svg"));
        }

        public MainPageViewModel ViewModel { get; } = new MainPageViewModel();
    }
}
