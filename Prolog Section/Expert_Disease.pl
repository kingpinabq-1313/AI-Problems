symptom(fever).
symptom(cough).
symptom(headache).

disease(flu).
disease(cold).

has(flu, fever).
has(flu, headache).
has(cold, cough).

diagnose(Disease) :-
    has(Disease, Symptom),
    symptom(Symptom).