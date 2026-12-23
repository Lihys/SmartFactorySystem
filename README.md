# SmartFactorySystem — מסמך הגדרת הפרויקט (מערכת לניהול מפעל)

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
תכונות עיקריות: שם מפעל דינמי (factoryName), הגדרות מפעל מוכלות (FactoryConfig config), ומערכי בעלות דינמיים לעובדים (Employee**), לקווי ייצור (ProductionLine**), למכונות (Machine**) ולכלל פקודות העבודה (WorkOrder**).
תפקיד: ישות העל שמייצגת את המפעל כולו (אינה אדם) ומרכזת את כל התפעול. זו המחלקה היחידה ש-main פונה אליה לצורך גיוס עובדים, פתיחת קווים, העברת מכונות בין קווים, הקצאת פקודות עבודה, בדיקות איכות, הפקת דוח איכות מפעלי (מתוך פקודות העבודה) וחישוב שכר חודשי כולל.
קישורים ובעלות:
הכלה (Composition): מכילה ישירות את FactoryConfig config.
בעלות בלעדית על מערכים דינמיים: הבעלים הבלעדי של המערך ההטרוגני Employee** ושל המערכים ProductionLine**, Machine** ו-WorkOrder** (אחראית בלעדית ליצירתם ולשחרורם בדיסטרקטור).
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
ShiftSupervisor (ראש משמרת – הורשה מרובה מ-FloorTechnician ומ-QualityInspector)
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
WorkOrder (פקודת עבודה / אצוות ייצור)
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

---
## 3. התאמה מלאה לדרישות הפרויקט
### 10 מחלקות: Factory, FactoryConfig, Employee, FloorTechnician, QualityInspector, ShiftSupervisor, ProductionLine, Machine, WorkOrder, BatchQualityLog.
```text
3 הורשות, מהן לפחות אחת מרובה:
FloorTechnician יורשת מ-Employee (virtual public).
QualityInspector יורשת מ-Employee (virtual public).
הורשה מרובה: ShiftSupervisor יורשת ציבורית הן מ-FloorTechnician והן מ-QualityInspector.
מחלקה אבסטרקטית אחת לפחות: Employee מגדירה מתודות וירטואליות טהורות (calculateMonthlySalary() const = 0, printInfo() const = 0, clone() const = 0) ודיסטרקטור וירטואלי (virtual ~Employee()).
לפחות 2 מחלקות עם הקצאות דינמיות (מימוש "הרביעייה"): BatchQualityLog (char** records) ו-WorkOrder (char* description), וכן Machine, Employee, FloorTechnician, Factory ו-ProductionLine.
לפחות 2 מחלקות שמכילות מחלקות אחרות (Composition):
Factory מכילה אובייקט FactoryConfig config.
WorkOrder מכילה אובייקט BatchQualityLog qualityLog.
לפחות 2 מחלקות עם מערכים, לפחות אחד מהם מערך הטרוגני:
Factory מחזיקה מערך הטרוגני Employee** employees (וכן את מערכי הבעלות ProductionLine**, Machine**, WorkOrder**).
ProductionLine מחזיקה מערך מצביעים WorkOrder** lineOrders המצביע לפקודות העבודה הספציפיות מתוך Factory השייכות לקו זה.
לפחות אובייקט אחד המוכל כ-& (רפרנס): ProductionLine מחזיקה את התכונה const FactoryConfig& config, המאותחלת בשורת האתחול של הבנאי ומפנה אל אובייקט ה-FactoryConfig המוכל בתוך Factory.
5 אופרטורים מעומסים (מעבר ל-operator=): operator<<, operator+=, operator==, operator[], ו-operator++ (Prefix & Postfix).
4. אופרטורים מעומסים (מעבר ל-operator=)
operator<< – הדפסת מצב מלא של Factory (עובדים, קווים, מכונות ופקודות) לזרם ostream& עם תמיכה בשרשור (cout << factory;).
operator+= – הוספת מצביע Employee* אל המערך ההטרוגני של Factory (factory += emp;).
operator== – השוואה בין שני מופעי WorkOrder ובין שני מופעי Employee בצורה פולימורפית (עם dynamic_cast).
operator[] – גישה לעובד ב-Factory (factory[index]) ולפקודת עבודה בקו ב-ProductionLine (line[index]) לפי אינדקס.
operator++ (Prefix ו-Postfix) – קידום כמות היחידות שבוצעו ב-WorkOrder (++(*wo) ו-(*wo)++).
5. תפריט אינטראקטיבי ב-main עם 8 פעולות (כולן מול Factory)
גיוס והוספת עובד חדש למערך ההטרוגני של Factory (FloorTechnician, QualityInspector או ShiftSupervisor) באמצעות operator+=.
הוספת מכונה חדשה (Machine) או פתיחת קו ייצור חדש (ProductionLine) ב-Factory ושיבוץ מכונה לקו.
העברת מכונה (Machine) מקו ייצור אחד לקו ייצור אחר דרך Factory (ניתוק מקו המקור ושיבוץ ברפרנס בקו היעד).
יצירת פקודת עבודה (WorkOrder) חדשה ב-Factory ושיוך מצביע אליה בתוך מערך הפקודות של קו ייצור ספציפי.
הפעלת מכונה וקידום פקודת עבודה על ידי FloorTechnician (קידום כמות באמצעות operator++), או דיווח ותיקון תקלה במכונה.
ביצוע בדיקת איכות לפקודת עבודה על ידי QualityInspector או ShiftSupervisor, המאשר/פוסל את הפקודה ומתעד ישירות ב-BatchQualityLog המוכל בתוך ה-WorkOrder.
הצגת דוח מפעל מלא, דוח איכות כולל וחישוב שכר – הדפסת המפעל והפקודות באמצעות operator<< ו-operator[], הפעלת printAllQualityLogs() וחישוב פולימורפי של calculateTotalPayroll().
השוואת פקודות עבודה או עובדים במפעל באמצעות operator==.
6. היקף הפרויקט ומצב נוכחי (Part 1 Scope)
מה כלול בשלב זה: כל 10 קבצי ה-.h (FactoryConfig.h, BatchQualityLog.h, Machine.h, WorkOrder.h, Employee.h, FloorTechnician.h, QualityInspector.h, ShiftSupervisor.h, ProductionLine.h, Factory.h) ו-main.cpp עם תפריט מלא של 8 פעולות.
מגבלות קורס: ללא STL וללא templates. שמירה על חסימת העתקה/השמה (= delete) למניעת שכפול של Factory ושל היררכיית Employee.
מצב קומפילציה: בשלב הראשון, הקבצים מתוכננים לעבור קומפילציה נקייה ללא מימוש מלא של קבצי ה-.cpp (ולכן שלב ה-linker יושלם בחלק הבא של הפרויקט).
```