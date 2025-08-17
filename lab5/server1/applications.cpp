#include "applications.h"

Applications::Applications(CommParams& comPars, int argc, char *argv[]) : QCoreApplication(argc, argv) {
    com = new Communicator(comPars);
    if (com->isReady()) {
        connect(com, &Communicator::recieved, this, &Applications::Message);
        connect(this, &Applications::send, com, &Communicator::send);
    }
    poly = Polynom();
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
        TArray roots(nums.size() - 1);
        for (int i = 1; i < nums.size(); i++) {
            roots.setElement(i - 1, number(nums[i].toString().toStdString()));
        }
        poly = Polynom(number(nums[0].toString().toStdString()), roots);
        response["message"] = QJsonValue("success");
        resp.setObject(response);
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
            poly.setCoefficient(number(val.toStdString()));
        } else {
            poly.setRoot(idx, number(val.toStdString()));
        }
        response["message"] = QJsonValue("success");
        resp.setObject(response);
        emit send(resp.toJson());
        break;
    }
    case 3:
    {
        QString x = msg["x"].toString();
        number result = poly.evaluate(number(x.toStdString()));
        response["message"] = QJsonValue(QString::fromStdString(result.string()));
        resp.setObject(response);
        emit send(resp.toJson());
        break;
    }
    case 4:
    {
        int size = msg["size"].toInt();
        poly.resizeRoots(unsigned(size));
        response["message"] = QJsonValue("success");
        resp.setObject(response);
        emit send(resp.toJson());
        break;
    }
    case 5:
    {
        QString withRoots = QString::fromStdString(poly.StrR()), withCfs = QString::fromStdString(poly.StrC());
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
