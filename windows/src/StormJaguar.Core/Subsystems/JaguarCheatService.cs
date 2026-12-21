// Copyright (c) 2026 STORM TEAM. All rights reserved.
// Licensed under the Mozilla Public License, Version 2.0 (MPL-2.0).

using System.Text.Json;
using StormJaguar.Core.Configuration;
using StormJaguar.Core.Localization;
using StormJaguar.Core.Native;
using StormJaguar.Core.Paths;

namespace StormJaguar.Core.Subsystems;

/// <summary>
/// Manages per-ROM GameShark, ActionReplay, and GameGenie cheats and pushes them into storm_jaguar_core.dll.
/// </summary>
public sealed class JaguarCheatService
{
    private readonly List<JaguarCheatEntry> _cheats = [];
    private readonly object _lock = new();

    public IReadOnlyList<JaguarCheatEntry> Cheats
    {
        get
        {
            lock (_lock) return _cheats.ToList();
        }
    }

    public void LoadCheatsForRom(string romKey)
    {
        if (string.IsNullOrWhiteSpace(romKey)) return;
        string path = StormJaguarPaths.GetCheatsFilePath(romKey);
        lock (_lock)
        {
            _cheats.Clear();
            if (File.Exists(path))
            {
                try
                {
                    string json = File.ReadAllText(path);
                    var items = JsonSerializer.Deserialize(json, JaguarJsonContext.Default.ListJaguarCheatEntry);
                    if (items != null) _cheats.AddRange(items);
                }
                catch
                {
                }
            }
        }
    }

    public void SaveCheatsForRom(string romKey)
    {
        if (string.IsNullOrWhiteSpace(romKey)) return;
        try
        {
            Directory.CreateDirectory(StormJaguarPaths.CheatsDirectory);
            string path = StormJaguarPaths.GetCheatsFilePath(romKey);
            lock (_lock)
            {
                string json = JsonSerializer.Serialize(_cheats, JaguarJsonContext.Default.ListJaguarCheatEntry);
                File.WriteAllText(path, json);
            }
        }
        catch
        {
        }
    }

    public void AddCheat(JaguarCheatEntry entry, string romKey)
    {
        lock (_lock) _cheats.Add(entry);
        SaveCheatsForRom(romKey);
    }

    public void ToggleCheat(int index, string romKey)
    {
        lock (_lock)
        {
            if (index >= 0 && index < _cheats.Count)
            {
                _cheats[index].Enabled = !_cheats[index].Enabled;
            }
        }
        SaveCheatsForRom(romKey);
    }

    public void RemoveCheat(int index, string romKey)
    {
        lock (_lock)
        {
            if (index >= 0 && index < _cheats.Count)
            {
                _cheats.RemoveAt(index);
            }
        }
        SaveCheatsForRom(romKey);
    }

    public void ApplyToNative(nint nativeCtx, bool cheatsAllowed = true)
    {
        if (nativeCtx == nint.Zero || !NativeCoreBindings.IsAvailable) return;

        NativeCoreBindings.storm_jaguar_cheats_clear(nativeCtx);
        if (!cheatsAllowed) return;

        List<JaguarCheatEntry> snapshot;
        lock (_lock) snapshot = _cheats.Where(c => c.Enabled).ToList();

        foreach (var cheat in snapshot)
        {
            if (!string.IsNullOrWhiteSpace(cheat.Code))
            {
                NativeCoreBindings.storm_jaguar_cheat_add(
                    nativeCtx,
                    string.IsNullOrWhiteSpace(cheat.Name) ? JaguarLoc.T("CheatDefaultName") : cheat.Name,
                    cheat.Code,
                    1);
            }
        }
    }
}
