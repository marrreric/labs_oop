#include "applications.h"

Applications::Applications(CommParams& comPars, int argc, char *argv[]) : QCoreApplication(argc, argv) {
    com = new Communicator(comPars);
    if (com->isReady()) {
        connect(com, &Communicator::recieved, this, &Applications::Message);
        connect(this, &Applications::send, com, &Communicator::send);
    }
    m = COMPLEX;
    Cpoly = Polynom<complex>();
    Dpoly = Polynom<double>();
}

Applications::~Applications() {
    if (com != nullptr)
        delete com;
}

void Applications::Message(QByteArray bytes) {
    QJsonDocument msg = QJsonDocument::fromJson(bytes);
    QJsonDocument resp;
    QJsonObject response;
    response["option"] = msg["option"].toInt();
    switch (msg["option"].toInt()) {
    case 1:
    {
        if (!msg["values"].isArray()) return;
        QJsonArray nums = msg["values"].toArray();

        int type = msg["type"].toInt();
        TArray<complex> rC(nums.size() - 1);
        TArray<double> rD(nums.size() - 1);

        for (int i = 1; i < nums.size(); i++) {
            if (type == COMPLEX)
                rC.setElement(i - 1, complex(nums[i].toString().toStdString()));
            else
                rD.setElement(i - 1,  nums[i].toString().toDouble());
        }
        if (type == COMPLEX)
            Cpoly= Polynom<complex>(complex(nums[0].toString().toStdString()), rC);
        else
            Dpoly = Polynom<double>(nums[0].toString().toDouble(), rD);


        response["message"] = QJsonValue("success");
        resp.setObject(response);

        m = Mode(type);
        emit send(resp.toJson());
        break;
    }
    case 2:
    {
        if (!msg["values"].isArray()) return;
        QJsonArray vals = msg["values"].toArray();
        int idx = vals[0].toInt();
        QString val = vals[1].toString();
        if (idx == -1) {
            if (m == COMPLEX)
                Cpoly.setCoefficient(complex(val.toStdString()));
            else
                Dpoly.setCoefficient(val.toDouble());
        } else {
            if (m == COMPLEX)
                Cpoly.setRoot(idx, complex(val.toStdString()));
            else
                Dpoly.setRoot(idx, val.toDouble());
        }
        response["message"] = QJsonValue("success");
        resp.setObject(response);
        emit send(resp.toJson());
        break;
    }
    case 3:
    {
        QString x = msg["x"].toString();
        complex resC;
        double resD;
        if (m == COMPLEX)
            resC = Cpoly.evaluate(complex(x.toStdString()));
        else
            resD = Dpoly.evaluate(x.toDouble());

        response["message"] = QJsonValue(m == COMPLEX ? QString::fromStdString(resC.string()) : QString::number(resD));
        resp.setObject(response);
        emit send(resp.toJson());
        break;
    }
    case 4:
    {
        int size = msg["size"].toInt();
        if (m == COMPLEX)
            Cpoly.resizeRoots(unsigned(size));
        else
            Dpoly.resizeRoots(unsigned(size));

        response["message"] = QJsonValue("success");
        resp.setObject(response);
        emit send(resp.toJson());
        break;
    }
    case 5:
    {
        QString withRoots, withCfs;
        if (m == COMPLEX) {
            withRoots = QString::fromStdString(Cpoly.StrR());
            withCfs = QString::fromStdString(Cpoly.StrC());
        } else {
            withRoots = QString::fromStdString(Dpoly.StrR());
            withCfs = QString::fromStdString(Dpoly.StrC());
        }
        response["message"] = QJsonValue(withRoots + "\n" + withCfs);
        resp.setObject(response);
        emit send(resp.toJson());
        break;
    }
    default:
        response["message"] = QJsonValue("unsupported option");
        resp.setObject(response);
        emit send(resp.toJson());
    }
}
