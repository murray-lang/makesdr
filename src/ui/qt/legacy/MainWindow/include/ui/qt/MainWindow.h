#pragma once

#include <QMainWindow>
#include <radio-clients/qt/QtRadioClient.h>
#include <ui/qt/faces/FaceBase.h>
#include <ui/qt/widgets/QtBandDialog.h>
#include <ui/qt/widgets/QtStepper.h>

class QVBoxLayout;
class QtTimeSeriesChart;
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class QToolButton;

class MainWindow : public QMainWindow
{
  Q_OBJECT

public:
  // radioClient: for the settings type of the radio in use. Must outlive this.
  MainWindow(Config::Radio::Fields& radioConfig, QtRadioClient& radioClient, QWidget *parent = nullptr);
  ~MainWindow() override;

  // Starts the client and requests what the window needs. Returns at once;
  // the window is completed by handleRadioReady() once the replies are in.
  ResultCode connectRadio();

  // void customEvent(QEvent* event) override;
  bool eventFilter(QObject *watched, QEvent *event) override;

public slots:
  // void on_actionConfigure_triggered();
  void on_actionBand_triggered();
  void handleMainStep(int step);
  void on_actionKeypad_triggered();
  // void on_actionMode_triggered();
  // void on_actionLevels_triggered();
  void handleRadioReady(ResultCode rc);
  void handleRadioSettings(const IRadioSettingsView* settings);
  // void handleReceiverAudio(const RealSamplesMax* data, uint32_t length, uint32_t sampleRate);
  void handleRxMetering(const RxMeteringMessage* metering);
  void handleSpectrum(const SpectrumMessage* spectrum);
  // void handleTransmitterIq( const ComplexSamplesMax* data, uint32_t length, uint32_t sampleRate );
  // void handleTransmitterAudio(const RealSamplesMax* data, uint32_t length, uint32_t sampleRate);

protected:
  void closeActiveToolbarPopups();

private:
  void initializeWindow();

  void setFaceByName(const Config::Ui::FaceString& faceName);

  void addModeButton();
  void addModeMenuToButton(const ModeList* modes);
  QMenu* createModeMenu(const ModeList* modes);
  void updateModeButton(const Mode* mode);

  void addAgcButton();
  void updateAgcButton(AgcSpeed agcSpeed);
  QMenu* createAgcMenu();
  void updateBandButton(const Band* band);
  // void updateModeMenu(const Mode& mode);
  void addLevelsButton();
  void addConfigButton();
  void addStepper();
  void addBandButton();
  void addKeypadButton();
  void bandUpdateCallback(const char * bandName);

private:
  Config::Radio::Fields& m_radioConfig;
  Ui::MainWindow *ui;

  QtRadioClient& m_radioClient;
  QtBandDialog* m_bandDialog;
  BandUpdateCallback m_bandUpdateCallback;

  unique_ptr<FaceBase> m_pFace;
  QVBoxLayout* m_pFaceLayout;

  // Radio* m_pRadio;

  uint32_t m_reportedIqSampleRate;
  // RadioSettings m_radioSettingsCopy;

  QToolButton* m_modeButton;
  QMenu* m_modeMenu;
  QToolButton* m_bandButton;
  QtStepper* m_stepper;

  QToolButton* m_agcButton;
  QMenu* m_agcMenu;
};

