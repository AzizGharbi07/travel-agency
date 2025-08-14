# 🌍 Reisebüro-Management-Software

Eine umfassende Reisebüro-Management-Anwendung, entwickelt im Rahmen des **Programmierpraktikums II**. Die Software ermöglicht die Verwaltung von Kunden, Reisen und verschiedenen Buchungstypen mit erweiterten Konsistenzprüfungen und Geo-Visualisierung.

## ✨ Hauptfunktionen

### 📇 Kunden- und Reiseverwaltung
- Speicherung von Kundeninformationen und deren individuellen Reisen
- Hierarchische Struktur: **Kunde → Reise → Buchung**
- Vollständige CRUD-Operationen (Create, Read, Update, Delete)

### 🎫 Erweiterte Buchungstypen
- ✈️ **Flugbuchungen** (mit IATA-Codes)
- 🏨 **Hotelbuchungen** 
- 🚗 **Mietwagenreservierungen**
- 🚆 **Zugtickets**

### 🛡️ Konsistenzprüfungen
- Automatische Überprüfung von **Reiseüberlappungen**
- Erkennung **fehlender Hotelbuchungen**
- Prüfung auf **überlappende Hotel- und Mietwagenbuchungen**
- Validierung von **Datumslogik** und **Buchungszeiträumen**

### 🌍 Geo-Visualisierung
- Interaktive **Kartenansicht** aller Reisebuchungen
- **GeoJSON-Export** für externe GIS-Tools
- Visualisierung von **Start- und Zielorten**

### 📥 Datenimport/-export
- **JSON-basierter Datenaustausch**
- Unterstützung von **IATA-Codes** für internationale Flughäfen
- Backup- und Wiederherstellungsfunktion

## 🛠️ Technologiestack

| Komponente | Technologie |
|------------|-------------|
| **Programmiersprache** | C++11 |
| **Framework** | Qt 5.15+ |
| **GUI** | Qt Widgets |
| **Visualisierung** | QWebEngineView (Kartenansicht) |
| **Datenformat** | JSON |
| **Build-System** | qmake |
| **Kartendaten** | OpenStreetMap / Leaflet.js |

