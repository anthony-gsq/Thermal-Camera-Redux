// Optional buttons on the OpenCV HighGUI window's toolbar (Qt backend only).
// See qt_toolbar.h.

#include "qt_toolbar.h"

#if USE_QT_TOOLBAR /* [ */

#include <QApplication>
#include <QWidget>
#include <QToolBar>
#include <QAction>
#include <QStyle>
#include <QPointer>
#include <atomic>

// Written from the Qt GUI thread (inside waitKeyEx), read by the main loop.
static std::atomic<int> pendingKey( -1 );

// Becomes null by itself if the window, and with it the toolbar, is destroyed.
static QPointer<QAction> rotateAction;

void qtToolbarInstall( const char *windowName ) {
	if ( rotateAction || ! qApp ) {
		return; // Already installed, or HighGUI hasn't created its Qt application yet
	}

	const QString name = QString::fromUtf8( windowName );

	for ( QWidget *w : QApplication::topLevelWidgets() ) {
		// HighGUI names its window widget after the window name
		if ( w->objectName() != name && w->windowTitle() != name ) {
			continue;
		}
		QToolBar *toolBar = w->findChild<QToolBar *>();
		if ( ! toolBar ) {
			continue; // Window created without WINDOW_GUI_EXPANDED
		}

		toolBar->addSeparator();
		rotateAction = toolBar->addAction( w->style()->standardIcon( QStyle::SP_BrowserReload ), "Rotate" );
		rotateAction->setObjectName( "reduxRotate" );
		rotateAction->setToolTip( "Rotate display 90 degrees (key 8)" );
		QObject::connect( rotateAction.data(), &QAction::triggered, [] () { pendingKey = '8'; } );
		return;
	}
}

int qtToolbarPendingKey( void ) {
	return pendingKey.exchange( -1 );
}

#else /* ] [ */

void qtToolbarInstall( const char * ) { }
int  qtToolbarPendingKey( void ) { return -1; }

#endif /* ] USE_QT_TOOLBAR */
