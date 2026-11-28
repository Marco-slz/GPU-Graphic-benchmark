#include "database_management.h"
#include <QFile>
#include <QSqlError>
#include <stdexcept>

DatabaseManager::DatabaseManager()
{
    const QString dbPath = "assets/database/database.db";
    const bool isFirstRun = !QFile::exists(dbPath);

    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(dbPath);
    if (!db.open())
    {

        qCritical() << "Could not open database:" << db.lastError().text();
        throw std::runtime_error("could not open the database");
        return;
    }

    if (isFirstRun && !initializeDatabase())
    {

        qCritical() << "Could not initialize database.";
        throw std::runtime_error("could not initialize the database");
    }
}

bool DatabaseManager::initializeDatabase()
{

    QFile schemaFile(":/database/schema");

    if (!schemaFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qCritical() << "schema.sql could not be read: "
                    << schemaFile.errorString();
        return false;
    }

    const QString schema = QString::fromUtf8(schemaFile.readAll());
    const QStringList statements = schema.split(';', Qt::SkipEmptyParts);

    QSqlQuery query(db);

    for (const QString &statement : statements)
    {
        const QString sql = statement.trimmed();

        if (!sql.isEmpty() && !query.exec(sql))
        {
            qCritical() << "Error executing schema:" << query.lastError().text()
                        << "\nStatement:" << sql;
            return false;
        }
    }
    return true;
}

void DatabaseManager::storeGpu(const Gpu &gpu)
{
    if (!db.transaction())
    {
        db.rollback();
        throw std::runtime_error("Could not start transaction: " +
                                 db.lastError().text().toStdString());
    }
    QSqlQuery query(db);
    query.prepare("INSERT INTO devices(device_type, device_name, "
                  "device_description, model, vendor) "
                  "VALUES(:device_type, :device_name, :device_description, "
                  ":model, :vendor)");

    query.bindValue(":device_type", "GPU");
    query.bindValue(":device_name", QString::fromStdString(gpu.get_name()));
    query.bindValue(":device_description",
                    QString::fromStdString(gpu.get_description()));
    query.bindValue(":model", QString::fromStdString(gpu.get_model()));
    query.bindValue(":vendor", QString::fromStdString(gpu.get_vendor()));
    if (!query.exec())
    {
        db.rollback();
        throw std::runtime_error("Could not store GPU: " +
                                 query.lastError().text().toStdString());
    }
    const QVariant device_id = query.lastInsertId();
    query.prepare(
        "INSERT INTO gpu_properties(device_id, clock_speed, vram_capacity) "
        "VALUES(:device_id, :clock_speed, :vram_capacity)");
    
    query.bindValue(":device_id", device_id);
    query.bindValue(":clock_speed", gpu.get_clockSpeed());
    query.bindValue(":vram_capacity", gpu.get_vramCapacity());
    if (!query.exec())
    {
        db.rollback();
        throw std::runtime_error("Could not store GPU properties: " +
                                 query.lastError().text().toStdString());
    }
    if (!db.commit())
    {
        db.rollback();
        throw std::runtime_error("Could not commit GPU data: " +
                                 db.lastError().text().toStdString());
    }
}

void DatabaseManager::getStoredGpus(std::vector<Gpu> &storedGpus)
{

    QSqlQuery query(db);
    if (!query.prepare(
            "SELECT devices.id, devices.vendor, devices.model, devices.device_name, devices.device_description, "
            "gpu_properties.clock_speed, gpu_properties.vram_capacity, "
            "gpu_properties.unified "
            "FROM devices "
            "INNER JOIN gpu_properties "
            "ON devices.id = gpu_properties.device_id"))
    {
        throw std::runtime_error("Could not prepare GPU query: " +
                                 query.lastError().text().toStdString());
    }
    if (!query.exec())
    {
        throw std::runtime_error("Could not retrieve GPUs: " +
                                 query.lastError().text().toStdString());
    }
    while (query.next())
    {
        storedGpus.push_back(Gpu(query.value("id").toInt(),
                                query.value("device_name").toString().toStdString(),
                                query.value("device_description").toString().toStdString(),
                                query.value("vendor").toString().toStdString(),
                                query.value("model").toString().toStdString(),
                                query.value("unified").toBool(),
                                query.value("vram_capacity").toULongLong(),
                                query.value("clock_speed").toULongLong()));
    }
}

void DatabaseManager::deleteGpu(const Gpu& gpu)
{
    if (!db.transaction()) {
        throw std::runtime_error(
            "Could not start transaction: " +
            db.lastError().text().toStdString()
        );
    }

    QSqlQuery query(db);
    const int id = gpu.get_id();

    query.prepare(
        "DELETE FROM gpu_properties "
        "WHERE device_id = :id"
    );
    query.bindValue(":id", id);

    if (!query.exec()) {
        const auto error = query.lastError().text().toStdString();
        db.rollback();
        throw std::runtime_error("Could not delete GPU properties: " + error);
    }

    query.prepare("DELETE FROM devices WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        const auto error = query.lastError().text().toStdString();
        db.rollback();
        throw std::runtime_error("Could not delete GPU: " + error);
    }

    if (query.numRowsAffected() == 0) {
        db.rollback();
        throw std::runtime_error("GPU was not found.");
    }

    if (!db.commit()) {
        const auto error = db.lastError().text().toStdString();
        db.rollback();
        throw std::runtime_error("Could not commit GPU deletion: " + error);
    }
}