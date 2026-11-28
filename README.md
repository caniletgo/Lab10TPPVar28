# ElevatorPatternsLab - Lab 10 (Variant 28)

Author: Chernysh Iryna Vitaliivna, FIT 3-10
Domain: Elevator Call Accounting System (SQLite + sqlite_orm + Repository)
Implemented GoF Patterns:
  1. State (Registered -> Accepted -> Completed, Cancelled + transactional CallStatusHistory)
  2. Strategy (MaxNormalized, WeightedSum, NormalizedWeightedSum call priority)
  3. Observer (QueueMonitorObserver, ElevatorWorkLogObserver for CallRegistered & CallCompleted)
  4. Facade (ElevatorDispatchFacade unifying ORM repositories and behavioral patterns)
