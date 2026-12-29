#pragma once
#include <stdexcept>
#include <string>

namespace labo {

class ErreurLabo : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class ErreurValidation : public ErreurLabo {
public:
    using ErreurLabo::ErreurLabo;
};

class ErreurIntrouvable : public ErreurLabo {
public:
    using ErreurLabo::ErreurLabo;
};

class ErreurConflit : public ErreurLabo {
public:
    using ErreurLabo::ErreurLabo;
};

class ErreurFichier : public ErreurLabo {
public:
    using ErreurLabo::ErreurLabo;
};

} // namespace labo
