#include "PDGroveRules.h"

namespace DharmaGrove
{
static_assert(Next(Tree,Event::Inspect,false,false)==Tree);
static_assert(Next(Tree,Event::Inspect,false,true)==Fight);
static_assert(Next(Fight,Event::Inspect,false,true)==Fight);
static_assert(Next(Fight,Event::Speak,false,true)==Fight);
static_assert(Next(Tree,Event::Defeat,true,false)==Return);
static_assert(Next(Fight,Event::Defeat,true,false)==Return);
static_assert(Next(Fight,Event::Defeat,false,false)==Fight);
static_assert(Next(Return,Event::Speak,false,true)==Return);
static_assert(Next(Return,Event::Speak,true,false)==Return);
static_assert(Next(Return,Event::Speak,true,true)==Complete);
static_assert(Next(Complete,Event::Speak,true,true)==Complete);
static_assert(Next(Complete,Event::Defeat,true,true)==Complete);
static_assert(Next(-1,Event::Inspect,false,true)==-1);
static_assert(BreakStonefall(true,true,true,60.f));
static_assert(!BreakStonefall(true,true,true,59.f));
static_assert(!BreakStonefall(false,true,true,80.f));
static_assert(!BreakStonefall(true,false,true,80.f));
static_assert(!BreakStonefall(true,true,false,80.f));
}
