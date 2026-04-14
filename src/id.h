#ifndef BANKING_SYSTEM_SIMULATION_ID_H
#define BANKING_SYSTEM_SIMULATION_ID_H

class Id {
 public:
  explicit Id(int value) : id_(value) {}
  virtual ~Id() = default;

  int getId() const { return id_; }

 private:
  int id_;
};

#endif
