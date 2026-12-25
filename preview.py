"""Run the same QML as the CE application in a desktop window."""

from pathlib import Path
import sys

from PySide2.QtCore import QObject, Property, QUrl, Signal, Slot
from PySide2.QtGui import QGuiApplication
from PySide2.QtQuick import QQuickView


class DesktopViewer(QObject):
    renderStateChanged = Signal()

    def __init__(self, view):
        super().__init__(view)
        self.view = view
        view.visibilityChanged.connect(lambda _: self.renderStateChanged.emit())

    @Property(int, notify=renderStateChanged)
    def renderState(self):
        if self.view.visibility() == QQuickView.FullScreen:
            return 3
        if self.view.isVisible():
            return 1
        return 0

    @Slot()
    def openFullscreenView(self):
        self.view.showFullScreen()


def main():
    app = QGuiApplication(sys.argv)
    view = QQuickView()
    view.setTitle("Sensus Music")
    view.setResizeMode(QQuickView.SizeRootObjectToView)
    view.resize(768, 860)
    viewer = DesktopViewer(view)
    view.rootContext().setContextProperty("isHeadUnit", False)
    view.rootContext().setContextProperty("Viewer", viewer)
    view.setSource(QUrl.fromLocalFile(str(Path(__file__).parent / "qml" / "main.qml")))
    if view.status() != QQuickView.Ready:
        for error in view.errors():
            print(error.toString(), file=sys.stderr)
        return 1
    try:
        view.showFullScreen()
        return app.exec_()
    finally:
        view.setSource(QUrl())
        view.close()


if __name__ == "__main__":
    sys.exit(main())
