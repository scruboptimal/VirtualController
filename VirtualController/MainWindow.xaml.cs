using Microsoft.UI.Xaml;

namespace VirtualController
{
    public sealed partial class MainWindow : Window
    {
        static bool controllerOnly = true;
        public MainWindow()
        {
            InitializeComponent();

            if (controllerOnly)
            {
                this.Content = new ControllerPage();
            }
            else
            {
                this.Content = new MainPage(this);
            }
        }
    }
}
