// Copyright (c) 2026 STORM TEAM. All rights reserved.
// Licensed under the Mozilla Public License, Version 2.0 (MPL-2.0).

using Avalonia;
using Avalonia.Controls;
using Avalonia.Input;
using Avalonia.Layout;
using Avalonia.Media;
using Avalonia.Platform.Storage;
using Avalonia.Threading;
using Storm.AuroraFluid.Kit.Controls;
using Storm.AuroraFluid.Kit.Platform;
using Storm.AuroraFluid.Kit.Services;
using StormJaguar.Core.Configuration;
using StormJaguar.Core.Library;
using StormJaguar.Core.Localization;
using StormJaguar.Core.Native;
using StormJaguar.UI.Common;
using StormJaguar.UI.Views.Bento;
using StormJaguar.UI.Views.Emulation;
using StormJaguar.UI.Views.Inspector;
using StormJaguar.UI.Views.Modals;
using StormJaguar.UI.Views.Navigation;
using StormJaguar.UI.Views.Sections;
using StormJaguar.UI.Views.Settings;
using StormJaguar.UI.Views.Skins;
using StormJaguar.UI.Views.StatusBar;
using StormJaguar.UI.Views.TitleBar;

namespace StormJaguar.UI.Views;

public class StormJaguarMainView : Grid
{
    private readonly Window? _hostWindow;
    private readonly CustomTitleBar? _titleBar;
    private readonly Grid _bodyHeaderGrid;
    private readonly Grid _centerGrid;
    private readonly NavRailView _navRail;
    private readonly NavDockView _navDock;
    private readonly BentoWorkspaceView _bentoWorkspace;
    private readonly CatalogView _catalogView;
    private readonly JaguarSkinAndOverlayViews _skinsView;
    private readonly AchievementsView _achievementsView;
    private readonly NetplayView _netplayView;
    private readonly PlayerStatsView _statsView;
    private readonly SettingsView _settingsView;
    private readonly RomInspectorPane _inspectorPane;
    private readonly SingleScreenSessionView _emulationView;
    private readonly StormStatusBar _statusBar;
    private readonly DropImportOverlay _dropOverlay;
    private readonly AuroraModalHost _modalHost;
    private readonly StormTvCalibrationBackgroundControl _tvBgControl;
    private StormTvCalibrationFullscreenOverlay? _tvOverlay;

    private AuroraSearchBox? _searchBox;
    private Button? _fileMenuBtn;
    private Button? _emuMenuBtn;
    private Button? _toolsMenuBtn;
    private Button? _skinsMenuBtn;
    private Button? _configMenuBtn;
    private Button? _helpMenuBtn;
    private TextBlock? _stormTitleText;
    private TextBlock? _jaguarTitleText;
    private TextBlock? _subTitleText;

    public StormJaguarMainView(Window? hostWindow = null, bool includeTitleBar = true)
    {
        _hostWindow = hostWindow;
        ClipToBounds = true;
        Focusable = true;

        int rowOffset = includeTitleBar ? 1 : 0;
        int totalRows = includeTitleBar ? 4 : 3;
        RowDefinitions = includeTitleBar
            ? new RowDefinitions("Auto,Auto,*,Auto")
            : new RowDefinitions("Auto,*,Auto");

        _tvBgControl = new StormTvCalibrationBackgroundControl();
        Children.Add(_tvBgControl);
        Grid.SetRowSpan(_tvBgControl, totalRows);

        if (includeTitleBar)
        {
            _titleBar = new CustomTitleBar(_hostWindow);
            Children.Add(_titleBar);
            Grid.SetRow(_titleBar, 0);
        }

        _bodyHeaderGrid = BuildTopCommandAndHeader();
        Children.Add(_bodyHeaderGrid);
        Grid.SetRow(_bodyHeaderGrid, rowOffset);

        var workspaceGrid = new Grid { ColumnDefinitions = new ColumnDefinitions("Auto,*,Auto") };

        _navRail = new NavRailView();
        workspaceGrid.Children.Add(_navRail);

        _centerGrid = new Grid();
        _bentoWorkspace = new BentoWorkspaceView();
        _catalogView = new CatalogView { IsVisible = false };
        _skinsView = new JaguarSkinAndOverlayViews { IsVisible = false };
        _achievementsView = new AchievementsView { IsVisible = false };
        _netplayView = new NetplayView { IsVisible = false };
        _statsView = new PlayerStatsView { IsVisible = false };
        _settingsView = new SettingsView { IsVisible = false };
        _emulationView = new SingleScreenSessionView { IsVisible = false };

        _centerGrid.Children.Add(_bentoWorkspace);
        _centerGrid.Children.Add(_catalogView);
        _centerGrid.Children.Add(_skinsView);
        _centerGrid.Children.Add(_achievementsView);
        _centerGrid.Children.Add(_netplayView);
        _centerGrid.Children.Add(_statsView);
        _centerGrid.Children.Add(_settingsView);
        _centerGrid.Children.Add(_emulationView);
        workspaceGrid.Children.Add(_centerGrid);
        Grid.SetColumn(_centerGrid, 1);

        _inspectorPane = new RomInspectorPane((rom, tab) => ShowRomModal(rom, tab));
        workspaceGrid.Children.Add(_inspectorPane);
        Grid.SetColumn(_inspectorPane, 2);

        Children.Add(workspaceGrid);
        Grid.SetRow(workspaceGrid, rowOffset + 1);

        _navDock = new NavDockView { IsVisible = false };
        Children.Add(_navDock);
        Grid.SetRow(_navDock, rowOffset + 1);

        _statusBar = new StormStatusBar();
        Children.Add(_statusBar);
        Grid.SetRow(_statusBar, rowOffset + 2);

        _dropOverlay = new DropImportOverlay { IsVisible = false };
        Children.Add(_dropOverlay);
        Grid.SetRowSpan(_dropOverlay, totalRows);

        _modalHost = new AuroraModalHost();
        _modalHost.Closed += (_, _) =>
        {
            if (_emulationView.IsVisible && StormJaguarUiState.Instance.IsEmulationActive)
            {
                _emulationView.Focus();
            }
        };
        Children.Add(_modalHost);
        Grid.SetRowSpan(_modalHost, totalRows);

        DragDrop.SetAllowDrop(this, true);
        AddHandler(DragDrop.DragEnterEvent, (_, _) => _dropOverlay.IsVisible = true);
        AddHandler(DragDrop.DragLeaveEvent, (_, _) => _dropOverlay.IsVisible = false);
        AddHandler(DragDrop.DropEvent, OnDrop);

        KeyDown += OnRootKeyDown;
        StormJaguarUiState.Instance.NavSectionChanged += OnNavSectionChanged;
        StormJaguarUiState.Instance.SettingsTabRequested += tabIdx =>
        {
            StormJaguarUiState.Instance.SetNavSection(NavSectionKind.Settings);
            _settingsView.OpenTab(tabIdx);
        };
        StormJaguarUiState.Instance.CatalogUpdatesRequested += () => _catalogView.OpenUpdatesTab();
        StormJaguarUiState.Instance.EmulationStarted += _ => SwitchToEmulation(true);
        StormJaguarUiState.Instance.EmulationStopped += () => SwitchToEmulation(false);
        StormJaguarUiState.Instance.FullscreenChanged += OnFullscreenChanged;
        StormJaguarUiState.Instance.UpdateCheckRequested += manual => _ = CheckAndShowUpdateModalAsync(manual);
        StormJaguarUiState.Instance.RomModalRequested += ShowRomModal;
        StormJaguarUiState.Instance.CoverViewerRequested += ShowCoverViewer;
        StormJaguarUiState.Instance.RomDeleteRequested += ShowDeleteConfirmModal;
        JaguarLoc.LanguageChanged += _ => Dispatcher.UIThread.Post(ApplyHeaderTextsAndTheme);
        StormJaguarUiState.Instance.TvCalibrationChanged += ApplyTvCalibrationBackground;
        StormJaguarUiState.Instance.TvCalibrationPreviewRequested += ShowTvCalibrationOverlay;
        StormThemeBrushes.BindTheme(this, () => { ApplyHeaderTextsAndTheme(); ApplyTvCalibrationBackground(); });
        ApplyTvCalibrationBackground();

        _ = ScanLibraryAndCheckGameUpdatesAsync();

        if (StormJaguarUiState.Instance.Settings.AutoCheckUpdates)
        {
            DispatcherTimer.RunOnce(() => _ = CheckAndShowUpdateModalAsync(manual: false), TimeSpan.FromMilliseconds(1400));
        }
    }

    private async Task ScanLibraryAndCheckGameUpdatesAsync()
    {
        try
        {
            await StormJaguarUiState.Instance.Library.ScanDirectoriesAsync(StormJaguarUiState.Instance.Settings.RomDirectories);
            if (StormJaguarUiState.Instance.Settings.AutoCheckGameUpdates || StormJaguarUiState.Instance.Settings.SgwDirectPlayEnabled)
            {
                await StormJaguarUiState.Instance.RefreshCatalogAndUpdatesAsync(forceRefresh: false);
            }
        }
        catch
        {
        }
    }

    private Grid BuildTopCommandAndHeader()
    {
        var root = new Grid
        {
            RowDefinitions = new RowDefinitions("Auto,Auto"),
            Margin = new Thickness(0, 0, 0, 4)
        };

        var menuStrip = new StackPanel { Orientation = Orientation.Horizontal, Spacing = 4, Margin = new Thickness(14, 2, 14, 2) };
        _fileMenuBtn = CreateMenuButton(JaguarLoc.T("MenuFile"), ShowFileMenu);
        _emuMenuBtn = CreateMenuButton(JaguarLoc.T("MenuEmulation"), ShowEmulationMenu);
        _toolsMenuBtn = CreateMenuButton(JaguarLoc.T("MenuTools"), ShowToolsMenu);
        _skinsMenuBtn = CreateMenuButton(JaguarLoc.T("MenuSkins"), _ => StormJaguarUiState.Instance.SetNavSection(NavSectionKind.SkinsAndOverlays));
        _configMenuBtn = CreateMenuButton(JaguarLoc.T("MenuSettings"), _ => StormJaguarUiState.Instance.SetNavSection(NavSectionKind.Settings));
        _helpMenuBtn = CreateMenuButton(JaguarLoc.T("MenuHelp"), ShowHelpMenu);

        menuStrip.Children.Add(_fileMenuBtn);
        menuStrip.Children.Add(_emuMenuBtn);
        menuStrip.Children.Add(_toolsMenuBtn);
        menuStrip.Children.Add(_skinsMenuBtn);
        menuStrip.Children.Add(_configMenuBtn);
        menuStrip.Children.Add(_helpMenuBtn);
        root.Children.Add(menuStrip);

        var headerBar = new Grid
        {
            Margin = new Thickness(16, 6, 16, 6),
            ColumnDefinitions = new ColumnDefinitions("Auto,*,Auto")
        };
        var brandStack = new StackPanel { Orientation = Orientation.Horizontal, Spacing = 8, VerticalAlignment = VerticalAlignment.Center };
        _stormTitleText = new TextBlock { Text = "STORM", FontSize = 18, FontWeight = FontWeight.Black, Foreground = StormThemeBrushes.Accent, VerticalAlignment = VerticalAlignment.Center };
        _jaguarTitleText = new TextBlock { Text = "JAGUAR", FontSize = 18, FontWeight = FontWeight.Black, Foreground = StormThemeBrushes.PrimaryText, VerticalAlignment = VerticalAlignment.Center };
        _subTitleText = new TextBlock { Text = "- " + JaguarLoc.T("AppSubtitle"), FontSize = 12, Foreground = StormThemeBrushes.SecondaryText, VerticalAlignment = VerticalAlignment.Center, Margin = new Thickness(4, 0, 0, 0) };
        brandStack.Children.Add(_stormTitleText);
        brandStack.Children.Add(_jaguarTitleText);
        brandStack.Children.Add(_subTitleText);
        headerBar.Children.Add(brandStack);

        _searchBox = new AuroraSearchBox
        {
            PlaceholderText = JaguarLoc.T("SearchLibraryPlaceholder"),
            HotkeyHint = "Ctrl+K",
            MinWidth = 200,
            MaxWidth = 320,
            HorizontalAlignment = HorizontalAlignment.Right,
            VerticalAlignment = VerticalAlignment.Center
        };
        _searchBox.TextChanged += (_, _) => StormJaguarUiState.Instance.SetSearchQuery(_searchBox.Text ?? string.Empty);
        headerBar.Children.Add(_searchBox);
        Grid.SetColumn(_searchBox, 2);

        headerBar.PropertyChanged += (_, ch) =>
        {
            if (ch.Property == BoundsProperty && headerBar.Bounds.Width > 0)
            {
                double hw = headerBar.Bounds.Width;
                _subTitleText.IsVisible = hw >= 880;
                if (_searchBox != null)
                {
                    _searchBox.Width = hw >= 980 ? 320 : Math.Max(200, hw * 0.34);
                }
            }
        };

        root.Children.Add(headerBar);
        Grid.SetRow(headerBar, 1);
        return root;
    }

    private void ApplyHeaderTextsAndTheme()
    {
        var cfgTv = StormJaguarUiState.Instance.Settings;
        bool tvActive = cfgTv.TvCalibrationAsBackground && StormTvCalibrationModes.FromId(cfgTv.TvCalibrationMode) != StormTvCalibrationMode.Off;
        _bodyHeaderGrid.Background = tvActive ? Brushes.Transparent : StormThemeBrushes.ChromeSurface;
        if (_stormTitleText != null) _stormTitleText.Foreground = StormThemeBrushes.Accent;
        if (_jaguarTitleText != null) _jaguarTitleText.Foreground = StormThemeBrushes.PrimaryText;
        if (_subTitleText != null)
        {
            _subTitleText.Foreground = StormThemeBrushes.SecondaryText;
            _subTitleText.Text = "- " + JaguarLoc.T("AppSubtitle");
        }
        if (_searchBox != null)
        {
            _searchBox.PlaceholderText = JaguarLoc.T("SearchLibraryPlaceholder");
        }
        SetMenuText(_fileMenuBtn, JaguarLoc.T("MenuFile"));
        SetMenuText(_emuMenuBtn, JaguarLoc.T("MenuEmulation"));
        SetMenuText(_toolsMenuBtn, JaguarLoc.T("MenuTools"));
        SetMenuText(_skinsMenuBtn, JaguarLoc.T("MenuSkins"));
        SetMenuText(_configMenuBtn, JaguarLoc.T("MenuSettings"));
        SetMenuText(_helpMenuBtn, JaguarLoc.T("MenuHelp"));
    }

    private static void SetMenuText(Button? btn, string text)
    {
        if (btn == null) return;
        btn.Resources["ButtonBackgroundPointerOver"] = StormThemeBrushes.HoverSurface;
        btn.Resources["ButtonBackgroundPressed"] = StormThemeBrushes.RowSurface;
        if (btn.Content is TextBlock tb)
        {
            tb.Text = text;
            tb.Foreground = StormThemeBrushes.BodyText;
        }
    }

    private static Button CreateMenuButton(string text, Action<Button> onClick)
    {
        var btn = new Button
        {
            Padding = new Thickness(8, 4),
            Background = Brushes.Transparent,
            BorderThickness = new Thickness(0),
            CornerRadius = new CornerRadius(6),
            Cursor = new Cursor(StandardCursorType.Hand),
            Content = new TextBlock { Text = text, FontSize = 11.5, FontWeight = FontWeight.Medium, Foreground = StormThemeBrushes.BodyText }
        };
        btn.Resources["ButtonBackground"] = Brushes.Transparent;
        btn.Resources["ButtonBackgroundPointerOver"] = StormThemeBrushes.HoverSurface;
        btn.Resources["ButtonBackgroundPressed"] = StormThemeBrushes.RowSurface;
        btn.PointerEntered += (_, _) => btn.Background = StormThemeBrushes.HoverSurface;
        btn.PointerExited += (_, _) => btn.Background = Brushes.Transparent;
        btn.Click += (_, _) =>
        {
            AuroraTactileFeedbackService.Instance.PlayClick();
            onClick(btn);
        };
        return btn;
    }

    private static MenuItem CreateMenuItem(string header, Action action, bool enabled = true)
    {
        var item = new MenuItem { Header = header, IsEnabled = enabled };
        item.Click += (_, _) =>
        {
            AuroraTactileFeedbackService.Instance.PlayClick();
            action();
        };
        return item;
    }

    private void ShowFileMenu(Button anchor)
    {
        var flyout = new MenuFlyout();
        flyout.Items.Add(CreateMenuItem(JaguarLoc.T("MenuOpenRom"), () => _ = PickAndOpenRomAsync()));
        flyout.Items.Add(CreateMenuItem(JaguarLoc.T("MenuScanFolder"), () => _ = PickAndScanFolderAsync()));
        flyout.Items.Add(CreateMenuItem(JaguarLoc.T("MenuRescanLibrary"), () => _ = StormJaguarUiState.Instance.Library.ScanDirectoriesAsync(StormJaguarUiState.Instance.Settings.RomDirectories)));
        flyout.Items.Add(new Separator());
        flyout.Items.Add(CreateMenuItem(JaguarLoc.T("MenuExit"), () => AuroraTrayManager.Instance.RequestExit()));
        flyout.ShowAt(anchor, true);
    }

    private void ShowEmulationMenu(Button anchor)
    {
        bool active = StormJaguarUiState.Instance.IsEmulationActive;
        bool paused = StormJaguarUiState.Instance.IsPaused;
        var flyout = new MenuFlyout();
        flyout.Items.Add(CreateMenuItem(active ? (paused ? JaguarLoc.T("MenuResume") : JaguarLoc.T("MenuPause")) : JaguarLoc.T("LaunchGame"), () =>
        {
            if (active) StormJaguarUiState.Instance.TogglePause();
            else StormJaguarUiState.Instance.StartEmulation();
        }));
        flyout.Items.Add(new Separator());
        flyout.Items.Add(CreateMenuItem(JaguarLoc.T("MenuReset"), () => StormJaguarUiState.Instance.Emulator.Reset(), active));
        flyout.Items.Add(CreateMenuItem(JaguarLoc.T("MenuQuickSave"), () => StormJaguarUiState.Instance.Emulator.SaveState(0), active));
        flyout.Items.Add(CreateMenuItem(JaguarLoc.T("MenuQuickLoad"), () =>
        {
            if (StormJaguarUiState.Instance.RetroAchievements.IsFeatureAllowedInCurrentMode("loadstate"))
            {
                StormJaguarUiState.Instance.Emulator.LoadState(0);
            }
        }, active));
        flyout.ShowAt(anchor, true);
    }

    private void ShowToolsMenu(Button anchor)
    {
        var flyout = new MenuFlyout();
        flyout.Items.Add(CreateMenuItem(JaguarLoc.T("NavAchievements"), () => StormJaguarUiState.Instance.SetNavSection(NavSectionKind.Achievements)));
        flyout.Items.Add(CreateMenuItem(JaguarLoc.T("NavNetplay"), () => StormJaguarUiState.Instance.SetNavSection(NavSectionKind.Netplay)));
        flyout.Items.Add(CreateMenuItem(JaguarLoc.T("NavCatalog"), () => StormJaguarUiState.Instance.SetNavSection(NavSectionKind.Catalog)));
        flyout.Items.Add(CreateMenuItem(JaguarLoc.T("MenuSkins"), () => StormJaguarUiState.Instance.SetNavSection(NavSectionKind.SkinsAndOverlays)));
        flyout.Items.Add(new Separator());
        flyout.Items.Add(CreateMenuItem(JaguarLoc.T("MenuCommandPalette"), ShowCommandPalette));
        flyout.ShowAt(anchor, true);
    }

    private void ShowHelpMenu(Button anchor)
    {
        var flyout = new MenuFlyout();
        flyout.Items.Add(CreateMenuItem(JaguarLoc.T("MenuCheckUpdates"), () => StormJaguarUiState.Instance.RequestUpdateCheck(true)));
        flyout.Items.Add(CreateMenuItem(JaguarLoc.T("MenuAbout"), ShowAboutModal));
        flyout.ShowAt(anchor, true);
    }

    private void ShowAboutModal()
    {
        var card = new AuroraGlassCard { Width = 520, Padding = new Thickness(22), SpotlightEnabled = true };
        var sp = new StackPanel { Spacing = 10 };
        sp.Children.Add(new TextBlock { Text = $"STORM JAGUAR {JaguarLoc.AppVersion}", FontSize = 18, FontWeight = FontWeight.Black, Foreground = StormThemeBrushes.Accent });
        sp.Children.Add(new TextBlock { Text = JaguarLoc.T("AppSubtitle"), FontSize = 12.5, Foreground = StormThemeBrushes.PrimaryText, TextWrapping = TextWrapping.Wrap });
        sp.Children.Add(new TextBlock { Text = JaguarLoc.Format("MainCoresVersionFmt", NativeCoreBindings.GetVersionString()), FontSize = 11.5, Foreground = StormThemeBrushes.SecondaryText, TextWrapping = TextWrapping.Wrap });
        sp.Children.Add(new TextBlock { Text = $"{JaguarLoc.T("StatusGpuDeviceLabel")}: {SkiaLcdViewportControl.ActiveRendererInfo}", FontSize = 11.5, Foreground = StormThemeBrushes.SecondaryText, TextWrapping = TextWrapping.Wrap });
        sp.Children.Add(new TextBlock { Text = JaguarLoc.T("AboutOpenSourceDesc"), FontSize = 11.5, Foreground = StormThemeBrushes.BodyText, TextWrapping = TextWrapping.Wrap });

        sp.Children.Add(new TextBlock
        {
            Text = JaguarLoc.T("AboutCreditsTitle"),
            FontSize = 13,
            FontWeight = FontWeight.Bold,
            Foreground = StormThemeBrushes.Accent,
            Margin = new Thickness(0, 4, 0, 0)
        });
        var creditsScroll = new ScrollViewer
        {
            MaxHeight = 160,
            Content = new TextBlock
            {
                Text = JaguarLoc.T("AboutCreditsBody"),
                FontSize = 11,
                LineHeight = 16,
                Foreground = StormThemeBrushes.SecondaryText,
                TextWrapping = TextWrapping.Wrap
            }
        };
        sp.Children.Add(creditsScroll);

        var linkRow = new WrapPanel { Orientation = Orientation.Horizontal };
        void AddLink(string title, string url)
        {
            var lb = new AuroraVolumetricButton { Height = 28, Padding = new Thickness(10, 0), Margin = new Thickness(0, 0, 8, 4) };
            lb.Content = new TextBlock { Text = title, FontSize = 11, FontWeight = FontWeight.SemiBold, Foreground = StormThemeBrushes.Accent, VerticalAlignment = VerticalAlignment.Center };
            lb.Click += (_, _) => { try { System.Diagnostics.Process.Start(new System.Diagnostics.ProcessStartInfo(url) { UseShellExecute = true }); } catch { } };
            linkRow.Children.Add(lb);
        }
        AddLink(JaguarLoc.T("PrivacyPolicyLink"), "https://github.com/ReiKatari/STORM_JAGUAR/blob/main/PRIVACY_POLICY.md");
        AddLink("master1274 (4PDA)", "https://4pda.to/forum/index.php?showuser=5042804");
        AddLink(JaguarLoc.T("ThirdPartyLicensesLink"), "https://github.com/ReiKatari/STORM_JAGUAR/blob/main/THIRD_PARTY_LICENSES.md");
        sp.Children.Add(linkRow);

        var closeBtn = new AuroraVolumetricButton { Height = 34, MinWidth = 140, HorizontalAlignment = HorizontalAlignment.Center };
        closeBtn.Content = new TextBlock { Text = JaguarLoc.T("BackButtonLabel"), FontWeight = FontWeight.SemiBold, HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center };
        closeBtn.Click += (_, _) => _modalHost.Dismiss();
        sp.Children.Add(closeBtn);
        card.Content = sp;
        _modalHost.Show(card);
    }

    private async Task PickAndOpenRomAsync()
    {
        var top = TopLevel.GetTopLevel(this);
        if (top?.StorageProvider == null) return;
        var files = await top.StorageProvider.OpenFilePickerAsync(new FilePickerOpenOptions
        {
            Title = JaguarLoc.T("MenuOpenRom"),
            AllowMultiple = false,
            FileTypeFilter =
            [
                new FilePickerFileType(JaguarLoc.T("DialogRomFilterName")) { Patterns = ["*.gb", "*.gbc", "*.gba", "*.sgb", "*.min", "*.pocket", "*.zip", "*.7z"] },
                FilePickerFileTypes.All
            ]
        });
        string? path = files.Count > 0 ? files[0].TryGetLocalPath() : null;
        if (!string.IsNullOrWhiteSpace(path) && File.Exists(path))
        {
            StormJaguarUiState.Instance.StartRomFromPath(path);
        }
    }

    private async Task PickAndScanFolderAsync()
    {
        var top = TopLevel.GetTopLevel(this);
        if (top?.StorageProvider == null) return;
        var folders = await top.StorageProvider.OpenFolderPickerAsync(new FolderPickerOpenOptions { Title = JaguarLoc.T("MenuScanFolder"), AllowMultiple = false });
        string? folder = folders.Count > 0 ? folders[0].TryGetLocalPath() : null;
        if (!string.IsNullOrWhiteSpace(folder) && Directory.Exists(folder))
        {
            if (!StormJaguarUiState.Instance.Settings.RomDirectories.Contains(folder, StringComparer.OrdinalIgnoreCase))
            {
                StormJaguarUiState.Instance.Settings.RomDirectories.Add(folder);
                StormJaguarUiState.Instance.SaveSettings();
            }
            await StormJaguarUiState.Instance.Library.ScanDirectoriesAsync(StormJaguarUiState.Instance.Settings.RomDirectories);
        }
    }

    private async Task CheckAndShowUpdateModalAsync(bool manual)
    {
        StormUpdateModal? modal = null;
        if (manual)
        {
            modal = new StormUpdateModal(StormUpdateModal.UpdateModalMode.Checking, onRetry: () => _ = CheckAndShowUpdateModalAsync(true));
            modal.CloseRequested += () => _modalHost.Dismiss();
            _modalHost.Show(modal);
        }

        try
        {
            var curVer = AuroraDualMirrorUpdater.TryParseSemanticVersion(JaguarLoc.AppVersion, out var parsed) ? parsed : new Version(1, 9, 3);
            var updater = new AuroraDualMirrorUpdater();
            var res = await updater.CheckStormJaguarUpdateAsync(curVer, StormJaguarUiState.Instance.Settings.DefaultUpdateSource);

            await Dispatcher.UIThread.InvokeAsync(() =>
            {
                if (res.IsUpdateAvailable)
                {
                    string cleanNew = res.LatestVersion.ToString().TrimStart('v', 'V');
                    if (!manual && string.Equals(StormJaguarUiState.Instance.Settings.SkippedUpdateVersion, cleanNew, StringComparison.OrdinalIgnoreCase))
                    {
                        return;
                    }
                    if (modal == null)
                    {
                        modal = new StormUpdateModal(StormUpdateModal.UpdateModalMode.UpdateAvailable, res, onRetry: () => _ = CheckAndShowUpdateModalAsync(true));
                        modal.CloseRequested += () => _modalHost.Dismiss();
                        _modalHost.Show(modal);
                    }
                    else
                    {
                        modal.UpdateState(StormUpdateModal.UpdateModalMode.UpdateAvailable, res);
                    }
                }
                else if (manual && modal != null)
                {
                    modal.UpdateState(res.CheckSucceeded ? StormUpdateModal.UpdateModalMode.UpToDate : StormUpdateModal.UpdateModalMode.Error, res);
                }
            });
        }
        catch (Exception ex)
        {
            if (manual && modal != null)
            {
                var curVer = new Version(1, 9, 3);
                await Dispatcher.UIThread.InvokeAsync(() =>
                {
                    modal.UpdateState(StormUpdateModal.UpdateModalMode.Error, new AuroraUpdateCheckResult(false, curVer, curVer, string.Empty, string.Empty, null, "None", CheckSucceeded: false, ErrorMessage: ex.Message));
                });
            }
        }
    }

    private void ShowCommandPalette()
    {
        var palette = new CommandPaletteModal();
        palette.CloseRequested += () => _modalHost.Dismiss();
        _modalHost.Show(palette);
    }

    private void ShowRomModal(JaguarRomRecord rom, int tabIdx)
    {
        var modal = new RomDetailsModal(rom, tabIdx);
        modal.CloseRequested += () => _modalHost.Dismiss();
        _modalHost.Show(modal);
    }

    private void ShowCoverViewer(JaguarRomRecord rom)
    {
        var viewer = new CoverViewerModal(rom);
        viewer.CloseRequested += () => _modalHost.Dismiss();
        _modalHost.Show(viewer);
    }

    private void ShowDeleteConfirmModal(JaguarRomRecord rom)
    {
        if (rom.IsCloudSgw) return;
        var card = new AuroraGlassCard { Width = 440, Padding = new Thickness(22), SpotlightEnabled = true };
        var sp = new StackPanel { Spacing = 12 };
        sp.Children.Add(new TextBlock
        {
            Text = JaguarLoc.T("DeleteGameConfirmTitle"),
            FontSize = 16,
            FontWeight = FontWeight.Bold,
            Foreground = new SolidColorBrush(Color.Parse("#EF4444")),
            TextWrapping = TextWrapping.Wrap,
        });
        sp.Children.Add(new TextBlock
        {
            Text = string.Format(System.Globalization.CultureInfo.CurrentCulture, JaguarLoc.T("DeleteGameConfirmMsg"), rom.GetDisplayTitle(), rom.FileName),
            FontSize = 12.5,
            Foreground = StormThemeBrushes.BodyText,
            TextWrapping = TextWrapping.Wrap,
        });
        var btns = new StackPanel
        {
            Orientation = Orientation.Horizontal,
            Spacing = 12,
            HorizontalAlignment = HorizontalAlignment.Center,
            Margin = new Thickness(0, 6, 0, 0),
        };
        var cancelBtn = new AuroraVolumetricButton { Height = 36, MinWidth = 120 };
        cancelBtn.Content = new TextBlock { Text = JaguarLoc.T("ActionCancel"), FontWeight = FontWeight.SemiBold, HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center };
        cancelBtn.Click += (_, _) => _modalHost.Dismiss();
        var confirmBtn = new AuroraVolumetricButton { Height = 36, MinWidth = 140 };
        confirmBtn.Content = new TextBlock { Text = JaguarLoc.T("CtxDeleteGame"), FontWeight = FontWeight.Bold, Foreground = new SolidColorBrush(Color.Parse("#EF4444")), HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center };
        confirmBtn.Click += (_, _) =>
        {
            _modalHost.Dismiss();
            if (StormJaguarUiState.Instance.Library.DeleteLocalRom(rom, StormJaguarUiState.Instance.Settings))
            {
                StormJaguarUiState.Instance.SelectRom(null);
                StormJaguarUiState.Instance.NotifyStatus(JaguarLoc.T("ToastGameDeleted"));
            }
        };
        btns.Children.Add(cancelBtn);
        btns.Children.Add(confirmBtn);
        sp.Children.Add(btns);
        card.Content = sp;
        _modalHost.Show(card);
    }

    private void OnNavSectionChanged(NavSectionKind section)
    {
        if (StormJaguarUiState.Instance.IsEmulationActive) return;
        _bentoWorkspace.IsVisible = section is NavSectionKind.Library or NavSectionKind.Favorites or NavSectionKind.Recent;
        _catalogView.IsVisible = section == NavSectionKind.Catalog;
        _skinsView.IsVisible = section == NavSectionKind.SkinsAndOverlays;
        _achievementsView.IsVisible = section == NavSectionKind.Achievements;
        _netplayView.IsVisible = section == NavSectionKind.Netplay;
        _statsView.IsVisible = section == NavSectionKind.Stats;
        _settingsView.IsVisible = section == NavSectionKind.Settings;
        if (_catalogView.IsVisible) _ = _catalogView.EnsureLoadedAsync();
        if (_skinsView.IsVisible) _skinsView.RefreshBody();
        if (_achievementsView.IsVisible) _achievementsView.RefreshData();
        if (_netplayView.IsVisible) _netplayView.RefreshData();
        if (_statsView.IsVisible) _statsView.Refresh();
        UpdateResponsiveChrome();
    }

    private void SwitchToEmulation(bool active)
    {
        var sec = StormJaguarUiState.Instance.ActiveNavSection;
        _emulationView.IsVisible = active;
        _bodyHeaderGrid.IsVisible = !active;
        _bentoWorkspace.IsVisible = !active && sec is NavSectionKind.Library or NavSectionKind.Favorites or NavSectionKind.Recent;
        _catalogView.IsVisible = !active && sec == NavSectionKind.Catalog;
        _skinsView.IsVisible = !active && sec == NavSectionKind.SkinsAndOverlays;
        _achievementsView.IsVisible = !active && sec == NavSectionKind.Achievements;
        _netplayView.IsVisible = !active && sec == NavSectionKind.Netplay;
        _statsView.IsVisible = !active && sec == NavSectionKind.Stats;
        _settingsView.IsVisible = !active && sec == NavSectionKind.Settings;
        UpdateResponsiveChrome();
        if (active) _emulationView.Focus();
    }

    private void OnFullscreenChanged(bool isFullscreen)
    {
        if (_titleBar != null) _titleBar.IsVisible = !isFullscreen;
        _statusBar.IsVisible = !isFullscreen;
        if (!isFullscreen)
        {
            _bodyHeaderGrid.IsVisible = !StormJaguarUiState.Instance.IsEmulationActive;
            UpdateResponsiveChrome();
        }
    }

    private void UpdateResponsiveChrome()
    {
        double w = Bounds.Width;
        if (w <= 0) return;
        bool emulating = StormJaguarUiState.Instance.IsEmulationActive;
        bool isDesktop = w >= 840;
        _navRail.IsVisible = !emulating && isDesktop;
        _navDock.IsVisible = !emulating && !isDesktop;
        bool isLibrarySection = StormJaguarUiState.Instance.ActiveNavSection is NavSectionKind.Library or NavSectionKind.Favorites or NavSectionKind.Recent;
        _inspectorPane.IsVisible = !emulating && isDesktop && isLibrarySection && w >= 1120;
        _centerGrid.Margin = _navDock.IsVisible ? new Thickness(0, 0, 0, 76) : new Thickness(0);
    }

    public bool TryDismissOpenModal()
    {
        if (!_modalHost.IsOpen) return false;
        if (_modalHost.Content is StormUpdateModal upd) upd.RequestSafeClose();
        else _modalHost.Dismiss();
        return true;
    }

    protected override void OnPropertyChanged(AvaloniaPropertyChangedEventArgs change)
    {
        base.OnPropertyChanged(change);
        if (change.Property == BoundsProperty) UpdateResponsiveChrome();
    }

    private void OnRootKeyDown(object? sender, KeyEventArgs e)
    {
        if (e.Key == Key.K && (e.KeyModifiers & KeyModifiers.Control) != 0)
        {
            ShowCommandPalette();
            e.Handled = true;
            return;
        }
        if (e.Key == Key.F && (e.KeyModifiers & KeyModifiers.Control) != 0)
        {
            if (_settingsView.IsVisible)
            {
                _settingsView.FocusSearchBox();
            }
            else
            {
                _searchBox?.Focus();
            }
            e.Handled = true;
            return;
        }
        if (e.Key == Key.Escape && TryDismissOpenModal())
        {
            e.Handled = true;
        }
    }

    private void OnDrop(object? sender, DragEventArgs e)
    {
        _dropOverlay.IsVisible = false;
        var files = e.DataTransfer?.TryGetFiles();
        if (files == null) return;

        foreach (var item in files)
        {
            string? path = item.TryGetLocalPath();
            if (string.IsNullOrWhiteSpace(path)) continue;
            if (Directory.Exists(path))
            {
                if (!StormJaguarUiState.Instance.Settings.RomDirectories.Contains(path, StringComparer.OrdinalIgnoreCase))
                {
                    StormJaguarUiState.Instance.Settings.RomDirectories.Add(path);
                    StormJaguarUiState.Instance.SaveSettings();
                }
                _ = StormJaguarUiState.Instance.Library.ScanDirectoriesAsync([path]);
                AuroraTactileFeedbackService.Instance.PlayAchievementChime();
            }
            else if (File.Exists(path) && JaguarRomLibrary.IsSupportedRomExtension(path))
            {
                StormJaguarUiState.Instance.StartRomFromPath(path);
                AuroraTactileFeedbackService.Instance.PlayLaunchChord();
                break;
            }
        }
    }

    private void ApplyTvCalibrationBackground()
    {
        var s = StormJaguarUiState.Instance.Settings;
        bool active = s.TvCalibrationAsBackground && StormTvCalibrationModes.FromId(s.TvCalibrationMode) != StormTvCalibrationMode.Off;
        _tvBgControl.Configure(s.TvCalibrationMode, active, StormThemeBrushes.IsDark);
        _bodyHeaderGrid.Background = active ? Brushes.Transparent : StormThemeBrushes.ChromeSurface;
    }

    private void ShowTvCalibrationOverlay()
    {
        if (_tvOverlay != null)
        {
            Children.Remove(_tvOverlay);
            _tvOverlay = null;
        }
        var s = StormJaguarUiState.Instance.Settings;
        string toggleLbl = JaguarLoc.T("TvCalUseAsBackground");
        _tvOverlay = new StormTvCalibrationFullscreenOverlay(
            s.TvCalibrationMode,
            s.TvCalibrationAsBackground,
            StormThemeBrushes.IsDark,
            toggleLbl,
            (modeId, bgEnabled) =>
            {
                s.TvCalibrationMode = modeId;
                s.TvCalibrationAsBackground = bgEnabled;
                StormJaguarUiState.Instance.SaveSettings();
                StormJaguarUiState.Instance.NotifyTvCalibrationChanged();
            },
            () =>
            {
                if (_tvOverlay != null)
                {
                    Children.Remove(_tvOverlay);
                    _tvOverlay = null;
                }
            });
        Children.Add(_tvOverlay);
        Grid.SetRowSpan(_tvOverlay, RowDefinitions.Count);
        _tvOverlay.Focus();
    }
}
