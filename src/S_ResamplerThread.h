#ifndef S_RESAMPLERTHREAD_H
#define S_RESAMPLERTHREAD_H

#include <QThread>
#include "S_Util.h"
#include <QProcess>
#include <QTimer>

#include <QRegExp>
#include <QMutex>

//#include <boost/regex.hpp>

class S_ResamplerThread : public QThread
{
    Q_OBJECT
public:
    explicit S_ResamplerThread(QObject* parent);
    void run();

    void setInfFileNames(S_StringVector infFileNames);

private:
    S_StringVector m_infFileNames;
    QString m_processStandardOutput;

    QProcess* m_process;
    QTimer* m_process_timer;

    QString m_processFileName;
    qint64 m_processFilePos;

//    boost::regex* ex;
    QRegExp* exp;

    QMutex* m_mainFormMutex;
    bool* m_breakConversionPointer;

    bool breakConversion();
    void progressReset();

    int m_infFilesCount;
//    double m_progress_step;
    int m_currentInfFile;

    S_Util::ResampleVersion m_resampleVersionCurrent;

private slots:
//    void ReadStandardOutput();
    void processFinished();
    void processError(QProcess::ProcessError);
    void printOutput();

signals:
    void stopProcessTimer();

    void progressTextChanged(QString progressText);
    void progressBarValueChanged(int value);
    void appendLogText(QString logText);
};

#endif // S_RESAMPLERTHREAD_H
