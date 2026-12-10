using System.Windows;
using WangZip.Core;

namespace WangZip.App.Dialogs;

internal sealed record ExtractFailure(string Path, string Reason, bool CanRetry = true);

public partial class ExtractFailuresDialog : Window
{
    internal ExtractFailuresDialog(string summary, IReadOnlyList<ExtractFailure> failures)
    {
        InitializeComponent();
        Localizer.Apply(this);
        SummaryText.Text = summary + "\n" + Loc.F("풀지 못한 압축 파일: {0:N0}개", failures.Count);
        FailuresList.ItemsSource = failures;
        RetryButton.IsEnabled = failures.Any(failure => failure.CanRetry);
    }

    private void Retry_Click(object sender, RoutedEventArgs e) => DialogResult = true;
}
