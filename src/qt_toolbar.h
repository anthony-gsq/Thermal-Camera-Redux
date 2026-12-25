// Optional buttons on the OpenCV HighGUI window's toolbar.
//
// Only active when built with -DUSE_QT_TOOLBAR=1 against the same Qt that OpenCV's
// HighGUI uses (the build scripts detect this).  Otherwise these are no-ops, so the
// app behaves exactly as before on GTK or other HighGUI backends.

#ifndef QT_TOOLBAR_H
#define QT_TOOLBAR_H

// Add the buttons to the named window's toolbar if they aren't there yet.
// Cheap to call every frame; re-adds them if the window was recreated.
void qtToolbarInstall( const char *windowName );

// Returns the key of the last toolbar button pressed (e.g. '8' for Rotate), or -1.
// Toolbar buttons are handled exactly as if that key had been pressed.
int qtToolbarPendingKey( void );

#endif // QT_TOOLBAR_H
