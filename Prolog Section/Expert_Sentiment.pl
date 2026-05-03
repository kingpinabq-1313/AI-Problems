positive(good).
positive(happy).
positive(excellent).

negative(bad).
negative(sad).
negative(angry).

sentiment(X, positive) :- positive(X).
sentiment(X, negative) :- negative(X).