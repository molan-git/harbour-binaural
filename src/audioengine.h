#ifndef AUDIOENGINE_H
#define AUDIOENGINE_H

#include <QObject>
#include <QElapsedTimer>
#include <QTimer>
#include <QString>
#include <QUrl>
#include <QVariantList>
#include <QVector>
#include <QStringList>
#include <QHash>

#include "ambiencechannel.h"
#include "pcmchannel.h"

class BinauralGenerator;
class ColoredNoiseGenerator;
class SolfeggioGenerator;
class IsochronicGenerator;
class SequenceGenerator;

class AudioEngine : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool binauralPlaying
               READ isBinauralPlaying
               NOTIFY playingChanged)

    Q_PROPERTY(bool ambiencePlaying
               READ isAmbiencePlaying
               NOTIFY playingChanged)

    Q_PROPERTY(bool coloredNoisePlaying
               READ isColoredNoisePlaying
               NOTIFY playingChanged)

    Q_PROPERTY(bool solfeggioPlaying
               READ isSolfeggioPlaying
               NOTIFY playingChanged)

    Q_PROPERTY(bool solfeggioPaused
               READ isSolfeggioPaused
               NOTIFY playingChanged)

    Q_PROPERTY(bool isochronicPlaying
               READ isIsochronicPlaying
               NOTIFY playingChanged)

    Q_PROPERTY(bool isochronicPaused
               READ isIsochronicPaused
               NOTIFY playingChanged)

    Q_PROPERTY(bool sequencePlaying
               READ isSequencePlaying
               NOTIFY playingChanged)

    Q_PROPERTY(bool sequencePaused
               READ isSequencePaused
               NOTIFY playingChanged)

    Q_PROPERTY(QStringList sequencePresets
               READ sequencePresets
               NOTIFY sequencePresetsChanged)

    Q_PROPERTY(double sequenceProgress
               READ sequenceProgress
               NOTIFY sequenceProgressChanged)

    Q_PROPERTY(int sequenceRemainingSeconds
               READ sequenceRemainingSeconds
               NOTIFY sequenceProgressChanged)

    Q_PROPERTY(bool binauralPaused
               READ isBinauralPaused
               NOTIFY playingChanged)

    Q_PROPERTY(bool ambiencePaused
               READ isAmbiencePaused
               NOTIFY playingChanged)

    Q_PROPERTY(bool coloredNoisePaused
               READ isColoredNoisePaused
               NOTIFY playingChanged)

    // Custom sequence volume (Focus)
    Q_PROPERTY(int sequenceVolume
               READ sequenceVolume
               WRITE setSequenceVolume
               NOTIFY sequenceVolumeChanged)

    Q_PROPERTY(bool customSoundPlaying
               READ isCustomSoundPlaying
               NOTIFY customSoundChanged)

    Q_PROPERTY(bool customSoundPaused
               READ isCustomSoundPaused
               NOTIFY customSoundChanged)

    Q_PROPERTY(bool customSoundPlaylistActive
               READ isCustomSoundPlaylistActive
               NOTIFY customSoundChanged)

    Q_PROPERTY(QUrl customSoundSource
               READ customSoundSource
               WRITE setCustomSoundSource
               NOTIFY customSoundChanged)

    Q_PROPERTY(QString customSoundName
               READ customSoundName
               WRITE setCustomSoundName
               NOTIFY customSoundChanged)

    Q_PROPERTY(int customSoundVolume
               READ customSoundVolume
               WRITE setCustomSoundVolume
               NOTIFY customSoundChanged)

    Q_PROPERTY(bool customSoundLoop
               READ customSoundLoop
               WRITE setCustomSoundLoop
               NOTIFY customSoundChanged)

    Q_PROPERTY(bool customSoundCrossfade
               READ customSoundCrossfade
               WRITE setCustomSoundCrossfade
               NOTIFY customSoundChanged)

public:
    static constexpr int MaxAmbienceChannels = 3;
    static constexpr int SequencePollInterval = 250;

    explicit AudioEngine(QObject *parent = nullptr);
    ~AudioEngine() override;

    bool isBinauralPlaying() const;
    bool isAmbiencePlaying() const;
    bool isColoredNoisePlaying() const;

    bool isSolfeggioPlaying() const;
    bool isSolfeggioPaused() const;

    bool isIsochronicPlaying() const;
    bool isIsochronicPaused() const;

    // Sequence getters.
    bool isSequencePlaying() const;
    bool isSequencePaused() const;
    QStringList sequencePresets() const;
    double sequenceProgress() const;
    int sequenceRemainingSeconds() const;
    int sequenceVolume() const;

    bool isBinauralPaused() const;
    bool isAmbiencePaused() const;
    bool isColoredNoisePaused() const;

    bool isCustomSoundPlaying() const;
    bool isCustomSoundPaused() const;
    bool isCustomSoundPlaylistActive() const;

    QUrl customSoundSource() const;
    QString customSoundName() const;
    int customSoundVolume() const;
    bool customSoundLoop() const;
    bool customSoundCrossfade() const;

    Q_INVOKABLE void setCustomSoundSource(const QUrl &source);
    Q_INVOKABLE void setCustomSoundName(const QString &name);
    Q_INVOKABLE void setCustomSoundVolume(int volume);
    Q_INVOKABLE void setCustomSoundLoop(bool loop);
    Q_INVOKABLE void setCustomSoundCrossfade(bool crossfade);

    Q_INVOKABLE void fadeOutForSleepTimer();

    Q_INVOKABLE void start();
    Q_INVOKABLE void stop();
    Q_INVOKABLE void resumeBinaural();
    Q_INVOKABLE void pauseBinaural();
    Q_INVOKABLE void setFrequencyBand(const QString &band);
    Q_INVOKABLE void setBinauralFrequency(double carrier,
                                          double beat);

    // Ambience controls.
    Q_INVOKABLE void setAmbience(const QString &ambience);
    Q_INVOKABLE void pauseAmbience();
    Q_INVOKABLE void stopAmbience();
    Q_INVOKABLE void stopAmbienceByName(const QString &ambience);
    Q_INVOKABLE void resumeAmbience();

    // Colored Noise controls.
    Q_INVOKABLE void setColoredNoise(const QString &noise);
    Q_INVOKABLE void setNoiseWave(bool enabled,
                                  double depth,
                                  double periodSeconds);
    Q_INVOKABLE void pauseColoredNoise();
    Q_INVOKABLE void stopColoredNoise();
    Q_INVOKABLE void resumeColoredNoise();

    // Solfeggio controls.
    Q_INVOKABLE void setSolfeggio(const QVariantList &frequencies);
    Q_INVOKABLE void pauseSolfeggio();
    Q_INVOKABLE void resumeSolfeggio();
    Q_INVOKABLE void stopSolfeggio();
    Q_INVOKABLE void setSolfeggioVolume(int volume);

    // Isochronic tone controls.
    Q_INVOKABLE void setIsochronicPreset(const QString &preset);
    Q_INVOKABLE void setIsochronicFrequency(double carrier,
                                            double pulse);
    Q_INVOKABLE void startIsochronic();
    Q_INVOKABLE void pauseIsochronic();
    Q_INVOKABLE void resumeIsochronic();
    Q_INVOKABLE void stopIsochronic();
    Q_INVOKABLE void setIsochronicVolume(int volume);

    // SBaGen sequence controls.
    Q_INVOKABLE void startSequence(const QString &preset);
    Q_INVOKABLE void stopSequence();
    Q_INVOKABLE void pauseSequence();
    Q_INVOKABLE void resumeSequence();
    Q_INVOKABLE void setSequenceVolume(int volume);

    // Custom user-built sequence (Focus mixes).
    Q_INVOKABLE void setCustomSequenceSource(const QString &name,
                                             const QString &source);

    // Imported .sbg sequences (sequence drawer).
    Q_INVOKABLE bool importSequenceFile(
        const QUrl &fileUrl,
        const QString &customName = QString());
    Q_INVOKABLE void removeImportedSequence(const QString &name);
    Q_INVOKABLE bool isImportedSequence(const QString &name) const;

    /*
     * Tone voices (carrier/beat) of the first active tone-set of
     * a registered sequence or focus preset, for the FocusDrawer
     * sliders. Returns an empty list for unknown presets.
     */
    Q_INVOKABLE QVariantList focusPresetVoices(
        const QString &preset) const;

    // Custom user sound (mp3/ogg/wav) and playlist controls.
    Q_INVOKABLE void playCustomSound();
    Q_INVOKABLE void stopCustomSound();
    Q_INVOKABLE void pauseCustomSound();
    Q_INVOKABLE void resumeCustomSound();
    Q_INVOKABLE void playNextCustomSound();
    Q_INVOKABLE void playPreviousCustomSound();
    Q_INVOKABLE void restartCustomSound();
    Q_INVOKABLE void startCustomSoundPlaylist(const QVariantList &files,
                                              bool loopFolder);

    Q_INVOKABLE void setBinauralVolume(int volume);
    Q_INVOKABLE void setAmbienceVolume(int volume);
    Q_INVOKABLE void setColoredNoiseVolume(int volume);

signals:
    void playingChanged();
    void customSoundChanged();
    void sequenceProgressChanged();
    void sequenceVolumeChanged();
    void sequencePresetsChanged();
    void sequenceImportError(const QString &message);

private:
    void updatePlayingState();

    // Ambience implementation.
    void stopAmbiencesImmediately();
    void updateAmbienceState();
    void updateAmbienceMixScale();

    // Custom sound implementation.
    void playCustomTrack(int index);
    void handleCustomTrackFinished();

    // Sequence implementation.
    void updateSequencePoll();
    void loadImportedSequences();
    void registerImportedSequence(const QString &fileName);
    QString importedSequencesDir() const;
    QString importedNamePath(const QString &fileName) const;

    // Colored-noise volume.
    void applyPendingColoredNoiseVolume();
    int coloredNoiseTargetVolume() const;

    // Solfeggio volume.
    int solfeggioTargetVolume() const;

    // Isochronic volume.
    int isochronicTargetVolume() const;

    // PCM playback channels (own output, generator, fade-out).
    PcmChannel *m_binauralChannel;
    PcmChannel *m_noiseChannel;
    PcmChannel *m_solfeggioChannel;
    PcmChannel *m_isochronicChannel;
    PcmChannel *m_sequenceChannel;

    // Generators (parameter access only; lifetime owned by PcmChannel).
    BinauralGenerator *m_binauralGenerator;
    ColoredNoiseGenerator *m_noiseGenerator;
    SolfeggioGenerator *m_solfeggioGenerator;
    IsochronicGenerator *m_isochronicGenerator;
    SequenceGenerator *m_sequenceGenerator;

    // Three independent ambience channels.
    AmbienceChannel *m_ambienceChannels[MaxAmbienceChannels];

    // Dedicated custom user sound channel.
    AmbienceChannel *m_customChannel;

    // Sleep timer.
    QTimer *m_sleepTimerFadeTimer;
    QElapsedTimer m_sleepTimerFadeElapsed;
    QTimer *m_sequencePollTimer;

    double m_sleepTimerBinauralStartVolume;
    int m_sleepTimerAmbienceStartVolumes[MaxAmbienceChannels];
    double m_sleepTimerColoredNoiseStartVolume;
    double m_sleepTimerSolfeggioStartVolume;
    double m_sleepTimerIsochronicStartVolume;
    double m_sleepTimerSequenceStartVolume;
    int m_sleepTimerCustomStartVolume;

    // Custom sound playlist.
    QVector<QUrl> m_playlistUrls;
    QVector<QString> m_playlistNames;
    int m_playlistIndex;
    bool m_playlistLoop;
    bool m_playlistActive;

    // Custom sound settings.
    QUrl m_customSource;
    QString m_customName;
    int m_customVolume;
    int m_sequenceVolume;
    bool m_customLoop;
    bool m_customCrossfade;
    bool m_customManualStop;

    // Colored-noise volume debounce timer.
    QTimer *m_coloredNoiseVolumeTimer;

    // Audio settings.
    double m_beatFrequency;
    double m_carrierFrequency;
    double m_isochronicCarrierFrequency;
    double m_isochronicPulseFrequency;

    int m_binauralVolume;
    int m_ambienceVolume;
    int m_coloredNoiseVolume;
    int m_solfeggioVolume;
    int m_isochronicVolume;

    QString m_currentColoredNoise;
    QStringList m_sequencePresets;
    QHash<QString, QString> m_sequencePresetSources;

    // Imported .sbg sequences: display name -> stored file name.
    QStringList m_importedSequenceNames;
    QHash<QString, QString> m_importedSequenceFiles;

    // Preset currently playing (for removing while playing).
    QString m_activeSequenceName;

    // Selected solfeggio frequencies (Hz).
    QVector<double> m_solfeggioFrequencies;

    // Wave swell settings for the colored-noise channel.
    bool m_noiseWaveEnabled;
    double m_noiseWaveDepth;
    double m_noiseWavePeriod;
};

#endif
