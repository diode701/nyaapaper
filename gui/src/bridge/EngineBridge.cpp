#include "EngineBridge.hpp"

#include "engine/DbusEngine.hpp"
#include "engine/MockEngine.hpp"

#include <QGuiApplication>
#include <QScreen>

EngineBridge::EngineBridge(QObject *parent)
    : QObject(parent)
{
    scanScreens();
    m_monitors = m_detected;

    m_mock = qEnvironmentVariableIsSet("NYAA_MOCK");
    if (m_mock)
        m_engine = std::make_unique<MockEngine>();
    else
        m_engine = std::make_unique<DbusEngine>();

    connect(m_engine.get(), &IEngine::infoChanged, this, &EngineBridge::infoChanged);
    connect(m_engine.get(), &IEngine::engineExited, this, &EngineBridge::engineExited);
    connect(m_engine.get(), &IEngine::applyFinished, this, &EngineBridge::applyFinished);
    connect(m_engine.get(), &IEngine::daemonError, this, &EngineBridge::error);
    connect(m_engine.get(), &IEngine::runningChanged, this, [this](const QMap<QString, int> &running) {
        m_running.clear();
        for (auto it = running.cbegin(); it != running.cend(); ++it)
            m_running.insert(it.key(), it.value());
        emit runningChanged();
    });
}

void EngineBridge::scanScreens()
{
    m_detected.clear();
    for (const QScreen *screen : QGuiApplication::screens()) {
        const QString name = screen->name();
        if (!name.isEmpty())
            m_detected << name;
    }
    if (m_detected.isEmpty())
        m_detected = {QStringLiteral("eDP-1")};   // Settings.getMonitors() fallback
}

void EngineBridge::combineMonitors()
{
    QStringList all = m_detected;
    for (const QString &name : m_custom)
        if (!name.trimmed().isEmpty() && !all.contains(name.trimmed()))
            all << name.trimmed();
    if (all == m_monitors)
        return;
    m_monitors = all;
    emit monitorsChanged();
}

void EngineBridge::setCustomMonitors(const QStringList &names)
{
    m_custom = names;
    combineMonitors();
}

bool EngineBridge::detectMonitors()
{
    if (m_lastDetect.isValid() && m_lastDetect.elapsed() < kDetectCooldownMs)
        return false;
    m_lastDetect.start();
    scanScreens();
    combineMonitors();
    return true;
}
