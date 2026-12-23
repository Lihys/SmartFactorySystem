<h1 align="center" dir="rtl">SmartFactorySystem — מסמך הגדרת הפרויקט (מערכת לניהול מפעל)</h1>

<p dir="rtl" align="right">
    
הסיפור – מאחורי הקלעים של SmartFactorySystem

דמיינו מפעל ייצור מתקדם שמתחיל לפעול עם שחר. רגע לפני שהמשמרת נפתחת, המפעל (Factory) עצמו – הישות המנהלת המרכזית – כבר מחזיק בתוכו את ספר החוקים והמגבלות (FactoryConfig), את רשימת המכונות הניידות (Machine), את פקודות העבודה (WorkOrder) הממתינות לביצוע ואת כלל העובדים שלו.

על רצפת הייצור עובדים כתף אל כתף טכנאי רצפת הייצור (FloorTechnician) שמפעילים את המכונות, מקדמים את פקודות העבודה ומטפלים בתקלות בזמן אמת, לצד מבקרי האיכות (QualityInspector) שבודקים כל אצווה ומתעדים את הממצאים ישירות בתוך יומן בדיקות האיכות (BatchQualityLog) שצמוד לפקודת העבודה. מעל קווי הייצור מנצחים ראשי המשמרת (ShiftSupervisor) – עובדים רב-תחומיים המשלבים גם ידע טכני ותפעולי וגם סמכות לאישור או פסילת איכות.

בכל פעם שנפתחת הזמנה חדשה או שאחת המכונות נדרשת בגיבוי בקו אחר, המפעל מנתק את המכונה מקו המקור ומעביר אותה ישירות לקו הייצור (ProductionLine) שזקוק לה, משייך לקו מצביע לפקודות העבודה הרלוונטיות לו מתוך המאגר הכללי, ובסוף המשמרת מפיק דוח מצב מלא, דוח איכות כולל וחישוב שכר פולימורפי לכלל העובדים
</p>

---

<h2 dir="rtl" align="right">1. דיאגרמת מחלקות (Class Diagram)</h2>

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

<h2 dir="rtl" align="right">2. מבנה 10 המחלקות בעולם המפעל (תפקידים וקישורים)</h2>

<h3 dir="rtl" align="right"><span dir="ltr">Factory</span> - מנהל המערכת המרכזי, ישות המפעל</h3>

<p dir="rtl" align="right">
<strong>תכונות עיקריות:</strong>
שם מפעל דינמי (<code dir="ltr">factoryName</code>),
הגדרות מפעל מוכלות (<code dir="ltr">FactoryConfig config</code>),
ומערכי בעלות דינמיים לעובדים (<code dir="ltr">Employee**</code>),
לקווי ייצור (<code dir="ltr">ProductionLine**</code>),
למכונות (<code dir="ltr">Machine**</code>)
ולכלל פקודות העבודה (<code dir="ltr">WorkOrder**</code>).
</p>

<p dir="rtl" align="right">
<strong>תפקיד:</strong>
ישות העל שמייצגת את המפעל כולו (אינה אדם) ומרכזת את כל התפעול. זו המחלקה היחידה ש-<code>main</code> פונה אליה לצורך גיוס עובדים, פתיחת קווים, העברת מכונות בין קווים, הקצאת פקודות עבודה, בדיקות איכות, הפקת דוח איכות מפעלי (מתוך פקודות העבודה) וחישוב שכר חודשי כולל.
</p>

<p dir="rtl" align="right">
<strong>קישורים ובעלות:</strong>
</p>

<ul dir="rtl" align="right">
<li>
<strong>הכלה (Composition):</strong>
מכילה ישירות את <code dir="ltr">FactoryConfig config</code>.
</li>
<li>
<strong>בעלות בלעדית על מערכים דינמיים:</strong>
הבעלים הבלעדי של המערך ההטרוגני <code dir="ltr">Employee**</code>
ושל המערכים <code dir="ltr">ProductionLine**</code>,
<code dir="ltr">Machine**</code> ו-<code dir="ltr">WorkOrder**</code>
(אחראית בלעדית ליצירתם ולשחרורם בדיסטרקטור).
</li>
</ul>

---

<h3 dir="rtl" align="right"><span dir="ltr">FactoryConfig</span> - הגדרות תצורה של המפעל</h3>

<p dir="rtl" align="right">
<strong>תכונות עיקריות:</strong>
מגבלת עובדים מרבית (<code>maxEmployees</code>),
מגבלת קווי ייצור (<code>maxLines</code>),
מגבלת מכונות (<code>maxMachines</code>),
מגבלת פקודות עבודה (<code>maxOrders</code>)
ותעריף שעות נוספות (<code>overtimeRate</code>).
</p>

<p dir="rtl" align="right">
<strong>תפקיד:</strong>
מרכזת את כללי המסגרת והמגבלות התפעוליות של המפעל במקום אחד.
</p>

<p dir="rtl" align="right">
<strong>קישורים:</strong>
מוכלת כאובייקט פנימי בתוך <code>Factory</code>,
ומועברת כרפרנס קבוע (<code dir="ltr">const FactoryConfig&amp;</code>)
אל כל <code>ProductionLine</code> בשורת האתחול של הבנאי שלו,
כך שכל שינוי בהגדרות משתקף מיד בכל הקווים ללא שכפול.
</p>

---

<h3 dir="rtl" align="right"><span dir="ltr">Employee</span> - מחלקה אבסטרקטית, עובד במפעל</h3>

<p dir="rtl" align="right">
<strong>תכונות עיקריות:</strong>
מזהה עובד (<code>id</code>),
שם דינמי (<code>name</code>),
מספר משמרת (<code>shiftNumber</code>)
ושכר בסיס (<code>baseSalary</code>).
</p>

<p dir="rtl" align="right">
<strong>תפקיד:</strong>
מגדירה את החוזה המשותף לכלל עובדי המפעל ומונעת יצירת עובד חסר תפקיד.
מגדירה פולימורפיזם אמיתי באמצעות מתודות וירטואליות טהורות:
</p>

<ul dir="rtl" align="right">
  <li>חישוב שכר חודשי &emsp;<code dir="ltr">calculateMonthlySalary() const = 0</code></li>
  <li>הדפסת פרטים &emsp;&emsp;<code dir="ltr">printInfo() const = 0</code></li>
  <li>שכפול פולימורפי &emsp;<code dir="ltr">clone() const = 0</code></li>
  <li>דיסטרקטור וירטואלי.</li>
  <li>אופרטור השוואה וירטואלי.</li>
</ul>

<p dir="rtl" align="right">
<strong>קישורים:</strong>
משמשת כמחלקת בסיס וירטואלית (<code dir="ltr">virtual public</code>)
עבור <code>FloorTechnician</code> ועבור <code>QualityInspector</code>,
ומאוחסנת במערך ההטרוגני <code dir="ltr">Employee**</code>
בתוך <code>Factory</code>.
</p>

---

<h3 dir="rtl" align="right"><span dir="ltr">FloorTechnician</span> - טכנאי רצפת ייצור</h3>

<p dir="rtl" align="right">
<strong>תכונות עיקריות:</strong>
קוד עמדה (<code>stationCode</code>),
כמות יחידות שיוצרו (<code>producedUnits</code>),
התמחות טכנית בהקצאה דינמית (<code>specialty</code>)
ומספר תקלות שתוקנו (<code>repairedTickets</code>).
</p>

<p dir="rtl" align="right">
<strong>תפקיד:</strong>
מאחדת את התפעול והאחזקה ברצפת הייצור – הטכנאי מפעיל את המכונה בקו,
מקדם פקודות עבודה, ובעת תקלה גם מתקן את המכונה בהתאם להתמחותו.
מממשת חישוב שכר חודשי הכולל בונוסים על תפוקה ותיקונים.
</p>

<p dir="rtl" align="right">
<strong>קישורים:</strong>
יורשת וירטואלית מ-<code>Employee</code>,
משמשת כהורה ראשון עבור <code>ShiftSupervisor</code>,
ופועלת ישירות מול <code>Machine</code>
(<code>operateMachine</code>, <code>repairMachine</code>)
ומול <code>WorkOrder</code> (קידום יחידות).
</p>

---

<h3 dir="rtl" align="right"><span dir="ltr">QualityInspector</span> - מבקר איכות</h3>

<p dir="rtl" align="right">
<strong>תכונות עיקריות:</strong>
כמות אצוות שנבדקו (<code>inspectedBatches</code>),
כמות אצוות שנפסלו (<code>rejectedBatches</code>)
ודרגת הסמכה (<code>certificationLevel</code>).
</p>

<p dir="rtl" align="right">
<strong>תפקיד:</strong>
עובד עצמאי במפעל האחראי לבדוק פקודות עבודה, לאשר או לפסול אותן,
ולתעד את ממצאי הבדיקה ישירות בתוך יומן האיכות המוכל בפקודת העבודה.
מממשת חישוב שכר חודשי לפי היקף בדיקות והסמכה.
</p>

<p dir="rtl" align="right">
<strong>קישורים:</strong>
יורשת וירטואלית מ-<code>Employee</code>
(נשמרת כעובד עצמאי במערך ההטרוגני של <code>Factory</code>),
משמשת כהורה שני עבור <code>ShiftSupervisor</code>,
ופועלת ישירות מול <code>WorkOrder</code>
באמצעות <code>inspectOrder</code>.
</p>

---

<h3 dir="rtl" align="right"><span dir="ltr">ShiftSupervisor</span> - ראש משמרת</h3>

<p dir="rtl" align="right">
<strong>תכונות עיקריות:</strong>
מצביע לקו הייצור המנוהל (<code dir="ltr">ProductionLine* managedLine</code>)
ובונוס ניהול (<code>managementBonus</code>).
</p>

<p dir="rtl" align="right">
<strong>תפקיד:</strong>
מפקח על קו ייצור במשמרת ומשלב גם יכולת גיבוי טכני/תפעולי של מכונות
וגם סמכות בקרת איכות ואישור חריגות.
מממשת חישוב שכר חודשי המשלב תפעול, איכות וניהול.
</p>

<p dir="rtl" align="right">
<strong>קישורים:</strong>
מממשת הורשה מרובה מ-<code>FloorTechnician</code>
ומ-<code>QualityInspector</code>
(פתרון בעיית היהלום בעזרת <code dir="ltr">virtual public Employee</code>),
ומחזיקה מצביע ללא בעלות (<code dir="ltr">ProductionLine*</code>)
אל הקו שתחת אחריותה.
</p>

---

<h3 dir="rtl" align="right"><span dir="ltr">ProductionLine</span> - קו ייצור</h3>

<p dir="rtl" align="right">
<strong>תכונות עיקריות:</strong>
מזהה קו (<code>lineId</code>),
רפרנס להגדרות המפעל (<code dir="ltr">const FactoryConfig&amp; config</code>),
מצביע למכונה המשובצת כרגע (<code dir="ltr">Machine* assignedMachine</code>),
מערך מצביעים לפקודות העבודה של הקו
(<code dir="ltr">WorkOrder** lineOrders, lineOrderCount</code>)
ומצביע לראש המשמרת (<code dir="ltr">ShiftSupervisor* supervisor</code>).
</p>

<p dir="rtl" align="right">
<strong>תפקיד:</strong>
מנהל את פעילות קו הייצור הספציפי – מריץ את פקודות העבודה המשויכות אליו
על המכונה המשובצת לו.
</p>

<p dir="rtl" align="right">
<strong>קישורים ובעלות:</strong>
</p>

<ul dir="rtl" align="right">
<li>
מנוהל בתוך מערך הקווים של <code>Factory</code>.
</li>
<li>
<strong>רפרנס:</strong>
מחזיק <code dir="ltr">const FactoryConfig&amp; config</code>
המפנה לתצורה המוכלת בתוך <code>Factory</code>.
</li>
<li>
<strong>קישורים ללא בעלות (Non-Owning):</strong>
מצביע למכונה בבעלות <code>Factory</code>.
ניתן לנתק ולהעביר מכונה לקו אחר באמצעות
<code dir="ltr">assignMachine(Machine&amp; m)</code>
ו-<code dir="ltr">detachMachine()</code>.
</li>
<li>
מחזיק מערך מצביעים <code>lineOrders</code>
המצביע אך ורק לפקודות העבודה הספציפיות מתוך
<code dir="ltr">Factory::allOrders</code> המשויכות לקו זה.
</li>
<li>
בדיסטרקטור משוחרר רק מערך המצביעים
(<code dir="ltr">delete[] lineOrders</code>)
ללא מחיקת אובייקטי ה-<code>WorkOrder</code> או ה-<code>Machine</code>.
</li>
</ul>

---

<h3 dir="rtl" align="right"><span dir="ltr">Machine</span> — מכונת ייצור</h3>

<p dir="rtl" align="right">
<strong>תכונות עיקריות:</strong>
מזהה מכונה (<code>machineId</code>),
שם דגם דינמי (<code>modelName</code>),
סטטוס תקינות (<code>operational</code>)
ושעות עבודה מצטברות (<code>workHours</code>).
</p>

<p dir="rtl" align="right">
<strong>תפקיד:</strong>
מייצגת מכונה פיזית ניידת המבצעת מחזורי עבודה (<code>runCycle</code>),
מדווחת תקלות (<code>reportFault</code>)
ועוברת תיקון (<code>repair</code>).
</p>

<p dir="rtl" align="right">
<strong>קישורים:</strong>
מוחזקת בבעלות מלאה של <code>Factory</code>
(<code dir="ltr">Machine** machines</code>),
משובצת לקווי ייצור ומועברת ברפרנס (<code dir="ltr">Machine&amp;</code>)
בעת שיבוץ או העברה בין קווים, או בעת תפעול ותיקון
על ידי <code>FloorTechnician</code> או <code>ShiftSupervisor</code>.
</p>

---

<h3 dir="rtl" align="right"><span dir="ltr">WorkOrder</span> — פקודת עבודה / אצוות ייצור</h3>

<p dir="rtl" align="right">
<strong>תכונות עיקריות:</strong>
מזהה פקודה (<code>orderId</code>),
תיאור עבודה דינמי (<code>description</code>),
כמות יעד (<code>targetQty</code>),
כמות שבוצעה (<code>completedQty</code>),
סטטוס אישור איכות (<code>qualityApproved</code>)
ויומן בדיקות איכות מוכל (<code dir="ltr">BatchQualityLog qualityLog</code>).
</p>

<p dir="rtl" align="right">
<strong>תפקיד:</strong>
מייצגת משימת/אצוות ייצור קונקרטית שיש להשלים, לבדוק ולתעד
את היסטוריית בדיקות האיכות שלה לכל אורך חייה.
מאחר שהיא מכילה את <code>BatchQualityLog</code>
וגם מקצה דינמית את <code>description</code>,
היא מיישמת את "הרביעייה" תוך זימון מפורש של בנאי ההעתקה/הזזה
והשמת <code>qualityLog</code>.
</p>

<p dir="rtl" align="right">
<strong>קישורים:</strong>
</p>

<ul dir="rtl" align="right">
<li>
מוחזקת במערך הבעלות הכללי <code dir="ltr">Factory::allOrders</code>.
</li>
<li>
משויכת באמצעות מצביע נוסף לתוך
<code dir="ltr">ProductionLine::lineOrders</code> של הקו המבצע.
</li>
<li>
מכילה (Composition) את <code dir="ltr">BatchQualityLog qualityLog</code>.
</li>
<li>
מקודמת על ידי <code>FloorTechnician</code>.
</li>
<li>
נבדקת ומתועדת על ידי <code>QualityInspector</code>
או <code>ShiftSupervisor</code>.
</li>
</ul>

---

<h3 dir="rtl" align="right"><span dir="ltr">BatchQualityLog</span> — יומן בדיקות איכות לאצווה</h3>

<p dir="rtl" align="right">
<strong>תכונות עיקריות:</strong>
מערך מחרוזות דינמי של רשומות בדיקה (<code dir="ltr">char** records</code>),
קיבולת (<code>capacity</code>)
וכמות נוכחית (<code>count</code>).
</p>

<p dir="rtl" align="right">
<strong>תפקיד:</strong>
מתעד את היסטוריית בדיקות האיכות, האישורים והפסילות של אצווה ספציפית,
תוך ניהול זיכרון דינמי מלא ("הרביעייה").
</p>

<p dir="rtl" align="right">
<strong>קישורים:</strong>
מוכל ישירות (Composition) בתוך <code>WorkOrder</code>
(ללא כפילות מיותרת במפעל או בקו),
ומעודכן דרכו בעת בדיקות של <code>QualityInspector</code>
ו-<code>ShiftSupervisor</code>.
</p>
