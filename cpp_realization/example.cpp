#include "turing-machine.hpp"

struct StateGoRight {};
struct StateAddOne{};
struct StateRewind{};

template<>
class Transition<StateGoRight, 1> {
public:
    constexpr static int write = 1;
    using direction = MoveRight;
    using next_state = StateGoRight;
};

template<>
class Transition<StateGoRight, 0> {
public:
    constexpr static int write = 0;
    using direction = MoveRight;
    using next_state = StateGoRight;
};

template<>
class Transition<StateGoRight, Blank> {
public:
    constexpr static int write = Blank;
    using direction = MoveLeft;
    using next_state = StateAddOne;
};

template<>
class Transition<StateAddOne, 1> {
public:
    constexpr static int write = 0;
    using direction = MoveLeft;
    using next_state = StateAddOne;
};

template<>
class Transition<StateAddOne, 0> {
public:
    constexpr static int write = 1;
    using direction = MoveLeft;
    using next_state = StateRewind;
};

template<int Sym>
class Transition<StateAddOne, Sym> {
public:
    constexpr static int write = 1;
    using direction = MoveStay;
    using next_state = Halt;
};

template<int Sym>
class Transition<StateRewind, Sym> {
public:
    constexpr static int write = Sym;
    using direction = MoveLeft;
    using next_state = StateRewind;
};

template<>
class Transition<StateRewind, Blank> {
public:
    constexpr static int write = Blank;
    using direction = MoveRight;
    using next_state = Halt;
};

int main() {
    using InitialConfig = MachineConfig<Tape<>, 1, Tape<0>, StateGoRight>;

    using FinalConfig = typename Run<InitialConfig>::type;


    using FinalLeftReversed = typename Invert<typename FinalConfig::left>::type;
    using LeftWithCurrent = typename Concatenate<FinalLeftReversed, Tape<FinalConfig::current>>::type;
    using FullFinalTape = typename Concatenate<LeftWithCurrent, typename FinalConfig::right>::type;

    PrintTape<FullFinalTape>::draw();

    return 0;
}
