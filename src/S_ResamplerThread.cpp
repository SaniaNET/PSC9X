#include "S_ResamplerThread.h"
#include "S_FormMain.h"

//#include <QDebug>
#include <QTemporaryFile>

#include <QRegExp>
#include <QTime>

S_ResamplerThread::S_ResamplerThread(QObject* parent) :
    QThread(parent)
{
    S_FormMain* mainForm = (S_FormMain*)(parent);

    m_mainFormMutex = mainForm->getMainFormMutex();
    m_breakConversionPointer = mainForm->getBreakConversionPointer();

    m_resampleVersionCurrent = mainForm->getResampleVersionCurrent();

    m_process = NULL;
}

bool S_ResamplerThread::breakConversion()
{
    bool result;
    m_mainFormMutex->lock();
    result = *m_breakConversionPointer;
    m_mainFormMutex->unlock();
    return result;
}

void S_ResamplerThread::progressReset()
{
    emit appendLogText(tr("Break."));
    emit progressBarValueChanged(0);
    emit progressTextChanged("");
}

void S_ResamplerThread::run()
{
    emit progressBarValueChanged(0);
    emit progressTextChanged(tr("Step %1 of %2. Resampling...").arg(3).arg(3));

    QString resample_resource_name = ":/PSC9X_Resample/";
    { // Block
        bool done = false;
        foreach(QString resampleVersionString, S_Util::ResampleVersionMap.keys())
            if(S_Util::ResampleVersionMap[resampleVersionString] == m_resampleVersionCurrent)
            {
                resample_resource_name += resampleVersionString;
                done = true;
                break;
            }

        if(!done)
        {
            emit appendLogText(tr("Resample version is incorrect."));
            return;
        }
    }

    QTemporaryFile* resample_temporary_file = QTemporaryFile::createNativeFile(resample_resource_name);
    if(!resample_temporary_file)
    {
        emit appendLogText(tr("Temporary file creation error."));
        return;
    }

    resample_temporary_file->setAutoRemove(false);
    resample_temporary_file->close();
    QString resample_temporary_file_name = resample_temporary_file->fileName();
    delete resample_temporary_file;

    QTemporaryFile* file = new QTemporaryFile;
    file->setAutoRemove(false);
    file->open();
    m_processFileName = file->fileName();
    file->close();
    delete file;

    m_process_timer = new QTimer();
    m_process_timer->moveToThread(this);
    m_process_timer->setInterval(100);
    m_process_timer->setSingleShot(false);

    connect(m_process_timer, SIGNAL(timeout()), this, SLOT(printOutput()));
    connect(this, SIGNAL(stopProcessTimer()), m_process_timer, SLOT(stop()));

    exp = new QRegExp("Cell ([0-9]+) of ([0-9]+) \\(([0-9]+\\.[0-9]{2})%\\); ([0-9]+:[0-9]{2}:[0-9]{2}) elapsed, ([0-9]+:[0-9]{2}:[0-9]{2}) remaining\\.\\.\\.", Qt::CaseSensitive);

    m_currentInfFile = -1;

    emit appendLogText(tr("Resampling started") + ": " + QTime::currentTime().toString());

    foreach(QString infFileName, m_infFileNames)
    {
        m_currentInfFile++;

        if(breakConversion())
            break;

        m_processStandardOutput = "";

        m_process = new QProcess;
        m_process->setProcessChannelMode(QProcess::MergedChannels);
        m_process->setStandardOutputFile(m_processFileName);
        connect(m_process, SIGNAL(finished(int, QProcess::ExitStatus)), this, SLOT(processFinished()));
        connect(m_process, SIGNAL(error(QProcess::ProcessError)), this, SLOT(processError(QProcess::ProcessError)));
//        connect(m_process, SIGNAL(error(QProcess::ProcessError)), this, SLOT(processFinished()));

        m_processFilePos = 0;
//        m_process->start("C:\\Devel\\Projects\\_FSX\\texture1\\resample.exe", QStringList() << infFileName);
        m_process->start(resample_temporary_file_name, QStringList() << infFileName);

        m_process_timer->start();

        exec();

        m_process->deleteLater();
        m_process = NULL;

//        QString aa = infFileName;

//        aa += " @";
    }

    QFile::remove(m_processFileName);
//    qDebug() << "QFile::remove(m_processFileName);";
    QFile::remove(resample_temporary_file_name);
//    qDebug() << "QFile::remove(resample_temporary_file_name);";

    delete m_process_timer;

//ss:
//    delete ex;
    delete exp;

    if(breakConversion())
    {
        progressReset();
    }
    else
    {
        emit appendLogText(tr("Resampling completed") + ": " + QTime::currentTime().toString());

        emit progressBarValueChanged(0);
        emit progressTextChanged("");
    }
}

void S_ResamplerThread::setInfFileNames(S_StringVector infFileNames)
{
    m_infFileNames = infFileNames;

    m_infFilesCount = m_infFileNames.count();

//    m_progress_step = 100.0 / m_infFilesCount;
}

//void S_ResamplerThread::ReadStandardOutput()
//{
//    QByteArray bytes = m_process->readAllStandardOutput();

//    qDebug() << QLatin1String(bytes);

////    m_processStandardOutput += QLatin1String(bytes);

////    emit updateOutput(bytes);
//}

void S_ResamplerThread::processFinished()
{
    emit stopProcessTimer();
//    m_process_timer->stop();
    printOutput();
    exit();
}

void S_ResamplerThread::processError(QProcess::ProcessError)
{
    emit stopProcessTimer();
//    m_process_timer->stop();
    printOutput();
    exit();
}

void S_ResamplerThread::printOutput()
{
    QFile file(m_processFileName);
    if (!file.open(QIODevice::ReadOnly))
        return;

    if (file.size() > m_processFilePos)
    {
        file.seek(m_processFilePos);
        m_processStandardOutput += file.readAll();
        m_processFilePos = file.pos();

        // Parse
        while(true)
        {
            int pos = m_processStandardOutput.indexOf("C");
            if(pos == -1)
            {
                m_processStandardOutput = "";
                break;
            }
            else
            {
                if(pos != 0)
                    m_processStandardOutput = m_processStandardOutput.mid(pos);

                exp->exactMatch(m_processStandardOutput);
                int matched_length = exp->matchedLength();
                QString processStandardOutputPart = m_processStandardOutput.left(matched_length);
                bool exact_match = exp->exactMatch(processStandardOutputPart);
                if(exact_match)
                {
                    QStringList captured_texts = exp->capturedTexts();

                    int progress_bar_value = (int)((captured_texts[3].toDouble() + m_currentInfFile * 100) / m_infFilesCount);
                    emit progressBarValueChanged(progress_bar_value);
                }

                if(matched_length == m_processStandardOutput.size() && !exact_match)
                    break;
                else
                    m_processStandardOutput = m_processStandardOutput.mid(matched_length);
            }
        }
    }
    file.close();

    if(m_process && breakConversion() && m_process->state() ==  QProcess::Running)
        m_process->kill();
}
