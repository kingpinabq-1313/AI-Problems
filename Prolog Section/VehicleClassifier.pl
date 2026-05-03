vehicle(car).
vehicle(bike).
vehicle(truck).

wheels(car, 4).
wheels(bike, 2).
wheels(truck, 6).

type(X, light) :- vehicle(X), wheels(X, W), W =< 4.
type(X, heavy) :- vehicle(X), wheels(X, W), W > 4.