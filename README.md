<h1 align="center" dir="rtl">SmartFactorySystem — מסמך הגדרת הפרויקט (מערכת לניהול מפעל)</h1>

המערכת מדמה ניהול מלא של מפעל ייצור כללי, המרכז תחת ישות ניהולית אחת (`Factory`) את כלל העובדים, קווי הייצור, המכונות, פקודות העבודה והגדרות התצורה. פונקציית ה-`main` מתקשרת אך ורק מול אובייקט ה-`Factory`, המהווה את הבעלים הבלעדי של משאבי המפעל ומנהל את הקשרים בין כל הרכיבים.

---

## 1. דיאגרמת מחלקות (Class Diagram)

```mermaid
classDiagram
    class Factory {
        -char* factoryName
        -FactoryConfig config
        -Employee** employees
        -int employeeCount
        -ProductionLine** lines
        -int lineCount
        -Machine** machines
        -int machineCount
        -WorkOrder** allOrders
        -int totalOrderCount
        +Factory(const char* name, int maxEmp, int maxLines, int maxMachines, int maxOrders, double overtimeRate)
        +~Factory()
        +Factory& operator+=(Employee* emp)
        +bool addMachine(Machine* m)
        +bool addProductionLine(int lineId, Machine* initialMachine)
        +bool moveMachine(int machineId, int fromLineId, int toLineId)
        +bool addWorkOrder(WorkOrder* order, int lineId)
        +double calculateTotalPayroll() const
        +void printAllQualityLogs() const
        +Employee* operator[](int index) const
        +friend ostream& operator<<(ostream& os, const Factory& f)
    }

    class FactoryConfig {
        -int maxEmployees
        -int maxLines
        -int maxMachines
        -int maxOrders
        -double overtimeRate
        +FactoryConfig(int maxEmp, int maxLines, int maxMachines, int maxOrders, double rate)
        +int getMaxEmployees() const
        +int getMaxLines() const
        +int getMaxMachines() const
        +int getMaxOrders() const
        +double getOvertimeRate() const
    }

    class Employee {
        <<abstract>>
        -int id
        -char* name
        -int shiftNumber
        -double baseSalary
        +Employee(int id, const char* name, int shift, double salary)
        +virtual ~Employee()
        +virtual double calculateMonthlySalary() const = 0
        +virtual void printInfo() const = 0
        +virtual Employee* clone() const = 0
        +virtual bool operator==(const Employee& other) const
    }

    class FloorTechnician {
        -int stationCode
        -int producedUnits
        -char* specialty
        -int repairedTickets
        +FloorTechnician(...)
        +~FloorTechnician() override
        +void operateMachine(Machine& m, WorkOrder& order)
        +void repairMachine(Machine& m)
        +double calculateMonthlySalary() const override
        +void printInfo() const override
        +Employee* clone() const override
    }

    class QualityInspector {
        -int inspectedBatches
        -int rejectedBatches
        -int certificationLevel
        +QualityInspector(...)
        +~QualityInspector() override
        +bool inspectOrder(WorkOrder& order, bool passed, const char* note)
        +double calculateMonthlySalary() const override
        +void printInfo() const override
        +Employee* clone() const override
    }

    class ShiftSupervisor {
        -ProductionLine* managedLine
        -double managementBonus
        +ShiftSupervisor(...)
        +~ShiftSupervisor() override
        +void assignLine(ProductionLine* line)
        +double calculateMonthlySalary() const override
        +void printInfo() const override
        +Employee* clone() const override
    }

    class ProductionLine {
        -int lineId
        -const FactoryConfig& config
        -Machine* assignedMachine
        -WorkOrder** lineOrders
        -int lineOrderCount
        -ShiftSupervisor* supervisor
        +ProductionLine(int id, const FactoryConfig& config, Machine* machine)
        +~ProductionLine()
        +void assignMachine(Machine& m)
        +Machine* detachMachine()
        +bool attachOrder(WorkOrder* order)
        +WorkOrder* operator[](int index) const
    }

    class Machine {
        -int machineId
        -char* modelName
        -bool operational
        -int workHours
        +Machine(int id, const char* model)
        +~Machine()
        +bool runCycle()
        +void reportFault()
        +void repair()
    }

    class WorkOrder {
        -int orderId
        -char* description
        -int targetQty
        -int completedQty
        -bool qualityApproved
        -BatchQualityLog qualityLog
        +WorkOrder(int id, const char* desc, int target, int logCap)
        +~WorkOrder()
        +bool addQualityRecord(const char* note)
        +const BatchQualityLog& getQualityLog() const
        +bool operator==(const WorkOrder& other) const
        +WorkOrder& operator++()
        +WorkOrder operator++(int)
    }

    class BatchQualityLog {
        -char** records
        -int capacity
        -int count
        +BatchQualityLog(int capacity)
        +~BatchQualityLog()
        +bool addRecord(const char* entry)
        +const char* getRecord(int index) const
    }

    Employee <|-- FloorTechnician : virtual
    Employee <|-- QualityInspector : virtual
    FloorTechnician <|-- ShiftSupervisor
    QualityInspector <|-- ShiftSupervisor

    Factory *-- FactoryConfig : config (Composition)
    Factory o-- Employee : employees (heterogeneous, owner)
    Factory o-- ProductionLine : lines (owner)
    Factory o-- Machine : machines (owner)
    Factory o-- WorkOrder : allOrders (owner)

    ProductionLine --> FactoryConfig : const ref &
    ProductionLine --> Machine : assignedMachine * (movable)
    ProductionLine o-- WorkOrder : lineOrders (non-owning subset)

    WorkOrder *-- BatchQualityLog : qualityLog (Composition)

    ShiftSupervisor --> ProductionLine : supervises *
    FloorTechnician ..> Machine : operates / repairs
    FloorTechnician ..> WorkOrder : advances
    QualityInspector ..> WorkOrder : inspects & logs
```

---
## 2. מבנה 10 המחלקות בעולם המפעל (תפקידים וקישורים)
### Factory (מנהל המערכת המרכזי – ישות המפעל)
```text
<p dir="rtl">תכונות עיקריות: שם מפעל דינמי (factoryName), הגדרות מפעל מוכלות (FactoryConfig config), ומערכי בעלות דינמיים לעובדים (Employee**), לקווי ייצור (ProductionLine**), למכונות (Machine**) ולכלל פקודות העבודה (WorkOrder**).
תפקיד: ישות העל שמייצגת את המפעל כולו (אינה אדם) ומרכזת את כל התפעול. זו המחלקה היחידה ש-main פונה אליה לצורך גיוס עובדים, פתיחת קווים, העברת מכונות בין קווים, הקצאת פקודות עבודה, בדיקות איכות, הפקת דוח איכות מפעלי (מתוך פקודות העבודה) וחישוב שכר חודשי כולל.
קישורים ובעלות:
הכלה (Composition): מכילה ישירות את FactoryConfig config.
בעלות בלעדית על מערכים דינמיים: הבעלים הבלעדי של המערך ההטרוגני Employee** ושל המערכים ProductionLine**, Machine** ו-WorkOrder** (אחראית בלעדית ליצירתם ולשחרורם בדיסטרקטור).<p/>
```
### FactoryConfig (הגדרות תצורה של המפעל)
```text
תכונות עיקריות: מגבלת עובדים מרבית (maxEmployees), מגבלת קווי ייצור (maxLines), מגבלת מכונות (maxMachines), מגבלת פקודות עבודה (maxOrders) ותעריף שעות נוספות (overtimeRate).
תפקיד: מרכזת את כללי המסגרת והמגבלות התפעוליות של המפעל במקום אחד.
קישורים: מוכלת כאובייקט פנימי בתוך Factory, ומועברת כרפרנס קבוע (const FactoryConfig&) אל כל ProductionLine בשורת האתחול של הבנאי שלו, כך שכל שינוי בהגדרות משתקף מיד בכל הקווים ללא שכפול.
```
### Employee (מחלקה אבסטרקטית – עובד במפעל)
```text
תכונות עיקריות: מזהה עובד (id), שם דינמי (name), מספר משמרת (shiftNumber) ושכר בסיס (baseSalary).
תפקיד: מגדירה את החוזה המשותף לכלל עובדי המפעל ומונעת יצירת עובד חסר תפקיד. מגדירה פולימורפיזם אמיתי באמצעות מתודות וירטואליות טהורות: חישוב שכר חודשי (calculateMonthlySalary() const = 0), הדפסת פרטים (printInfo() const = 0) ושכפול פולימורפי (clone() const = 0), לצד דיסטרקטור וירטואלי ואופרטור השוואה וירטואלי.
קישורים: משמשת כמחלקת בסיס וירטואלית (virtual public) עבור FloorTechnician ועבור QualityInspector, ומאוחסנת במערך ההטרוגני Employee** בתוך Factory.
```
### FloorTechnician (טכנאי רצפת ייצור – יורשת מ-Employee)
```text
תכונות עיקריות: קוד עמדה (stationCode), כמות יחידות שיוצרו (producedUnits), התמחות טכנית בהקצאה דינמית (specialty) ומספר תקלות שתוקנו (repairedTickets).
תפקיד: מאחדת את התפעול והאחזקה ברצפת הייצור – הטכנאי מפעיל את המכונה בקו, מקדם פקודות עבודה, ובעת תקלה גם מתקן את המכונה בהתאם להתמחותו. מממשת חישוב שכר חודשי הכולל בונוסים על תפוקה ותיקונים.
קישורים: יורשת וירטואלית מ-Employee, משמשת כהורה ראשון עבור ShiftSupervisor, ופועלת ישירות מול Machine (operateMachine, repairMachine) ומול WorkOrder (קידום יחידות).
```
### QualityInspector (מבקר איכות – יורשת מ-Employee)
```text
תכונות עיקריות: כמות אצוות שנבדקו (inspectedBatches), כמות אצוות שנפסלו (rejectedBatches) ודרגת הסמכה (certificationLevel).
תפקיד: עובד עצמאי במפעל האחראי לבדוק פקודות עבודה, לאשר או לפסול אותן, ולתעד את ממצאי הבדיקה ישירות בתוך יומן האיכות המוכל בפקודת העבודה. מממשת חישוב שכר חודשי לפי היקף בדיקות והסמכה.
קישורים: יורשת וירטואלית מ-Employee (נשמרת כעובד עצמאי במערך ההטרוגני של Factory), משמשת כהורה שני עבור ShiftSupervisor, ופועלת ישירות מול WorkOrder (inspectOrder).
```
### ShiftSupervisor (ראש משמרת – הורשה מרובה מ-FloorTechnician ומ-QualityInspector)
```text
תכונות עיקריות: מצביע לקו הייצור המנוהל (ProductionLine* managedLine) ובונוס ניהול (managementBonus).
תפקיד: מפקח על קו ייצור במשמרת ומשלב גם יכולת גיבוי טכני/תפעולי של מכונות וגם סמכות בקרת איכות ואישור חריגות. מממשת חישוב שכר חודשי המשלב תפעול, איכות וניהול.
קישורים: מממשת הורשה מרובה מ-FloorTechnician ומ-QualityInspector (פתרון בעיית היהלום בעזרת virtual public Employee), ומחזיקה מצביע לא-בעלים (ProductionLine*) אל הקו שתחת אחריותה.
```
### ProductionLine (קו ייצור)
```text
תכונות עיקריות: מזהה קו (lineId), רפרנס להגדרות המפעל (const FactoryConfig& config), מצביע למכונה המשובצת כרגע (Machine* assignedMachine), מערך מצביעים לפקודות העבודה של הקו (WorkOrder** lineOrders, lineOrderCount) ומצביע לראש המשמרת (ShiftSupervisor* supervisor).
תפקיד: מנהל את פעילות קו הייצור הספציפי – מריץ את פקודות העבודה המשויכות אליו על המכונה המשובצת לו.
קישורים ובעלות:
מנוהל בתוך מערך הקווים של Factory.
רפרנס (&): מחזיק const FactoryConfig& config המפנה לתצורה המוכלת בתוך Factory.
קישורים ללא בעלות (Non-Owning): מצביע למכונה בבעלות Factory (ניתן לנתק ולהעביר מכונה לקו אחר באמצעות assignMachine(Machine& m) ו-detachMachine()), ומחזיק מערך מצביעים lineOrders המצביע אך ורק לפקודות העבודה הספציפיות מתוך Factory::allOrders המשויכות לקו זה. בדיסטרקטור משוחרר רק מערך המצביעים (delete[] lineOrders) ללא מחיקת אובייקטי ה-WorkOrder או ה-Machine.
```
### Machine (מכונת ייצור)
```text
תכונות עיקריות: מזהה מכונה (machineId), שם דגם דינמי (modelName), סטטוס תקינות (operational) ושעות עבודה מצטברות (workHours).
תפקיד: מייצגת מכונה פיזית ניידת המבצעת מחזורי עבודה (runCycle), מדווחת תקלות (reportFault) ועוברת תיקון (repair).
קישורים: מוחזקת בבעלות מלאה של Factory (Machine** machines), משובצת לקווי ייצור ומועברת ברפרנס (Machine&) בעת שיבוץ/העברה בין קווים או בעת תפעול ותיקון על ידי FloorTechnician / ShiftSupervisor.
```
### WorkOrder (פקודת עבודה / אצוות ייצור)
```text
תכונות עיקריות: מזהה פקודה (orderId), תיאור עבודה דינמי (description), כמות יעד (targetQty), כמות שבוצעה (completedQty), סטטוס אישור איכות (qualityApproved) ויומן בדיקות איכות מוכל (BatchQualityLog qualityLog).
תפקיד: מייצגת משימת/אצוות ייצור קונקרטית שיש להשלים, לבדוק ולתעד את היסטוריית בדיקות האיכות שלה לכל אורך חייה. (מאחר שהיא מכילה את BatchQualityLog וגם מקצה דינמית את description, היא מיישמת את "הרביעייה" תוך זימון מפורש של בנאי ההעתקה/הזזה והשמת qualityLog).
קישורים: מוחזקת במערך הבעלות הכללי Factory::allOrders, משויכת באמצעות מצביע נוסף לתוך ProductionLine::lineOrders של הקו המבצע, מכילה (Composition) את BatchQualityLog qualityLog, מקודמת על ידי FloorTechnician ונבדקת/מתועדת על ידי QualityInspector או ShiftSupervisor.
```
### BatchQualityLog (יומן בדיקות איכות לאצווה)
```text
תכונות עיקריות: מערך מחרוזות דינמי של רשומות בדיקה (char** records), קיבולת (capacity) וכמות נוכחית (count).
תפקיד: מתעד את היסטוריית בדיקות האיכות, האישורים והפסילות של אצווה ספציפית תוך ניהול זיכרון דינמי מלא ("הרביעייה").
קישורים: מוכל ישירות (Composition) בתוך WorkOrder (ללא כפילות מיותרת במפעל או בקו), ומעודכן דרכו בעת בדיקות של QualityInspector ו-ShiftSupervisor.
```
