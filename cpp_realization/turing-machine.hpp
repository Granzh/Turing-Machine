#include <iostream>
#include <type_traits>

constexpr int Blank = -1;

// TAPE

template <int... xs> class Tape {
public:
  using type = Tape<xs...>;
  constexpr static int length = sizeof...(xs);
};

template <typename Lhs, typename Rhs> class Concatenate;

template <int... xs, int... ys> class Concatenate<Tape<xs...>, Tape<ys...>> {
public:
  using type = Tape<xs..., ys...>;
  constexpr static int length = sizeof...(xs) + sizeof...(ys);
};

// PRINT

template <int x> void print_symbol() {
  if constexpr (x != Blank) {
    std::cout << x;
  }
}

template <typename T> class PrintTape;

template <int... xs> class PrintTape<Tape<xs...>> {
public:
  static void draw() {
    (print_symbol<xs>(), ...);
    std::cout << "\n";
  }
};

// Сделать ленту как LeftTape<...>, CurrentSymbol, RightTape<...>

// Инвертирование ленты
template <typename> class Invert;

template <> class Invert<Tape<>> {
public:
  using type = Tape<>;
};

template <int x, int... xs> class Invert<Tape<x, xs...>> {
public:
  using type =
      typename Concatenate<typename Invert<Tape<xs...>>::type, Tape<x>>::type;
};

// Будем использовать две ленты левую и правую, левая будет инвертирована

// Получение первого значения в ленте и остатка
template <typename T> class First;
template <typename T> class Lasts;

template <int first, int... rest> class First<Tape<first, rest...>> {
public:
  constexpr static int value = first;
};

template <int first, int... rest> class Lasts<Tape<first, rest...>> {
public:
  using type = Tape<rest...>;
};

template <> class First<Tape<>> {
public:
  constexpr static int value = Blank;
};

template <> class Lasts<Tape<>> {
public:
  using type = Tape<>;
};

// Конфигурация машины Тьюринга

template <typename Left, int Current, typename Right, typename State>
class MachineConfig {
public:
  using left = Left;
  constexpr static int current = Current;
  using right = Right;
  using state = State;
};

// Переходики

template <typename Config, int NewCurrent, typename NewState>
class RewriteCurrentAndMoveRight;

template <typename Left, int Current, typename Right, typename State,
          int NewCurrent, typename NewState>
class RewriteCurrentAndMoveRight<MachineConfig<Left, Current, Right, State>,
                                 NewCurrent, NewState> {
public:
  using result =
      MachineConfig<typename Concatenate<Tape<NewCurrent>, Left>::type,

                    First<Right>::value,

                    typename Lasts<Right>::type,

                    NewState>;
};

template <typename Config, int NewCurrent, typename NewState>
class RewriteCurrentAndMoveLeft;

template <typename Left, int Current, typename Right, typename State,
          int NewCurrent, typename NewState>
class RewriteCurrentAndMoveLeft<MachineConfig<Left, Current, Right, State>,
                                NewCurrent, NewState> {
public:
  using result =
      MachineConfig<typename Lasts<Left>::type,

                    First<Left>::value,

                    typename Concatenate<Tape<NewCurrent>, Right>::type,

                    NewState>;
};

template <typename Config, int NewCurrent, typename NewState>
class RewriteCurrentAndMoveStay {
public:
  using result = MachineConfig<typename Config::left, NewCurrent,
                               typename Config::right, NewState>;
};

struct MoveLeft {};
struct MoveRight {};
struct MoveStay {};
struct Halt {};

template <typename State, int Symbol> class Transition;
// Transition дальше специализируем для каждого правила
// Пример: {using write = ...; using direction = ...; using next_state = ...;}

template <typename Config> class Step {
public:
  using Trans = Transition<typename Config::state, Config::current>;
  using dir = typename Trans::direction;

  using result = typename std::conditional_t<
      std::is_same_v<dir, MoveRight>,
      RewriteCurrentAndMoveRight<Config, Trans::write,
                                 typename Trans::next_state>,
      typename std::conditional_t<
          std::is_same_v<dir, MoveLeft>,
          RewriteCurrentAndMoveLeft<Config, Trans::write,
                                    typename Trans::next_state>,
          RewriteCurrentAndMoveStay<Config, Trans::write,
                                    typename Trans::next_state>>>::result;
};

template <typename Config> class Run {
public:
  using type = typename Run<typename Step<Config>::result>::type;
};

template <typename Left, int Current, typename Right>
class Run<MachineConfig<Left, Current, Right, Halt>> {
public:
  using type = MachineConfig<Left, Current, Right, Halt>;
};
