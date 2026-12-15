#ifndef UIICONS_H
#define UIICONS_H

#include <QIcon>

namespace UIIcons {

enum class Name {
    Open,
    Settings,
    Compare,
    PanelRight,
    ZoomIn,
    ZoomOut,
    Fit,
    More,
    Copy,
    Save,
    Undo,
    Redo,
    Crop,
    Folder,
    Play,
    Cancel,
    Download,
    Refresh,
    Trash,
    Check,
    Info,
    Sparkles,
    Palette,
};

// O motor recolore o SVG com a palette ativa no momento do desenho.
QIcon get(Name name);

} // namespace UIIcons

#endif // UIICONS_H
