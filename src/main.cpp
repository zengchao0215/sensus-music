#include <QColor>
#include <QCoreApplication>
#include <QGuiApplication>
#include <QQmlContext>
#include <QQuickView>
#include <QTimer>
#include <QTouchEvent>
#include <QUrl>

#include "DeviceLog.h"
#include "HmiShellBridge.h"
#include "ShellQmlObjects.h"

namespace {
const int kPortraitWidth = 768;
const int kPortraitHeight = 1024;
}

class MusicView : public QQuickView
{
    Q_OBJECT
    Q_PROPERTY(int canvasTop READ canvasTop NOTIFY canvasTopChanged)

public:
    MusicView() : m_viewer(0), m_touchSamples(0)
    {
        m_syncTimer.setSingleShot(true);
        connect(&m_syncTimer, SIGNAL(timeout()), this, SLOT(applyPortraitCanvas()));
        connect(this, SIGNAL(heightChanged(int)), this, SIGNAL(canvasTopChanged()));
        connect(this, SIGNAL(widthChanged(int)), this, SLOT(scheduleCanvasSync()));
        connect(this, SIGNAL(heightChanged(int)), this, SLOT(scheduleCanvasSync()));
        connect(this, SIGNAL(xChanged(int)), this, SLOT(scheduleCanvasSync()));
        connect(this, SIGNAL(yChanged(int)), this, SLOT(scheduleCanvasSync()));
    }

    void useShellLayout(ViewerObject* viewer)
    {
        m_viewer = viewer;
        connect(viewer, SIGNAL(renderStateAndPositionChanged(int,int,int,int,int)),
                this, SLOT(scheduleCanvasSync()));
    }

    int canvasTop() const
    {
        // The CE EGL viewport is bottom-aligned. QML and touch use this
        // same origin; a 1024-high canvas needs no Y correction.
        return qMax(0, kPortraitHeight - height());
    }

signals:
    void canvasTopChanged();

public slots:
    void applyPortraitCanvas()
    {
        if (!m_viewer || m_viewer->renderState() != ViewerObject::RenderStateFullscreen)
            return;

        const QRect tile(m_viewer->renderX(), m_viewer->renderY(),
                         m_viewer->renderWidth(), m_viewer->renderHeight());
        // HelloSensus expands only these two fullscreen rectangles. Keep the
        // original rectangle in Viewer so the shell still owns the safe area.
        if (tile != QRect(10, 56, 748, 856) && tile != QRect(0, 0, 748, 856))
            return;

        const QRect canvas(0, 0, kPortraitWidth, kPortraitHeight);
        if (geometry() == canvas)
            return;
        setGeometry(canvas);
        const QRect actual = geometry();
        DeviceLog::writef("MUSIC", "fullscreen tile=%d,%d %dx%d canvas=%d,%d %dx%d top=%d",
                          tile.x(), tile.y(), tile.width(), tile.height(),
                          actual.x(), actual.y(), actual.width(), actual.height(), canvasTop());
    }

private slots:
    void scheduleCanvasSync()
    {
        // The SDK publishes Viewer geometry before writing it to the window.
        // Correct the canvas after that write, including re-applied layouts.
        if (m_viewer && !m_syncTimer.isActive())
            m_syncTimer.start(0);
    }

protected:
    bool event(QEvent *event)
    {
        if (event->type() == QEvent::TouchBegin || event->type() == QEvent::TouchUpdate
                || event->type() == QEvent::TouchEnd) {
            QTouchEvent *touch = static_cast<QTouchEvent *>(event);
            const QPointF origin(0, canvasTop());
            QList<QTouchEvent::TouchPoint> points = touch->touchPoints();
            for (int i = 0; i < points.size(); ++i) {
                QTouchEvent::TouchPoint &point = points[i];
                point.setPos(point.screenPos() - origin);
                point.setScenePos(point.pos());
                point.setStartPos(point.startScreenPos() - origin);
                point.setStartScenePos(point.startPos());
                point.setLastPos(point.lastScreenPos() - origin);
                point.setLastScenePos(point.lastPos());
            }
            if (event->type() == QEvent::TouchBegin && !points.isEmpty() && m_touchSamples < 4) {
                ++m_touchSamples;
                const QTouchEvent::TouchPoint &point = points.first();
                DeviceLog::writef("MUSIC", "touch screen=%d,%d canvas=%d,%d top=%d",
                                  int(point.screenPos().x()), int(point.screenPos().y()),
                                  int(point.pos().x()), int(point.pos().y()), canvasTop());
            }
            touch->setTouchPoints(points);
        }
        return QQuickView::event(event);
    }

private:
    ViewerObject* m_viewer;
    QTimer m_syncTimer;
    int m_touchSamples;
};

int main(int argc, char *argv[])
{
    DeviceLog::initialize();
    DeviceLog::installQtMessageHandler();
    QGuiApplication app(argc, argv);
    app.setApplicationName(QString::fromWCharArray(L"\u97f3\u4e50\u64ad\u653e\u5668"));

    MusicView view;
    view.setTitle(app.applicationName());
    view.setColor(QColor(QLatin1String("#111d30")));
    view.setResizeMode(QQuickView::SizeRootObjectToView);
    registerHmiEnumsQmlTypes();

    HmiShellBridge shell(&view);
    view.useShellLayout(shell.viewerObject());
    if (!shell.initialize())
        return 1;
    view.applyPortraitCanvas();
    shell.viewerObject()->setTranslatedApplicationName(app.applicationName());
    shell.viewerObject()->setMainText(app.applicationName());
    shell.exposeToQml();
    view.rootContext()->setContextProperty("isHeadUnit", true);
    view.rootContext()->setContextProperty("headUnitView", &view);
    view.setSource(QUrl(QLatin1String("qrc:/music/main.qml")));
    DeviceLog::writef("QML", "Music load status=%d", int(view.status()));
    if (view.status() != QQuickView::Ready)
        return 1;

    // Register the normal host window; QML requests the HMI fullscreen layout
    // as soon as the shell enters the foreground expanded state.
    view.showNormal();
    return app.exec();
}

#include "main.moc"
