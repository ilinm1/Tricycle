//testing widgets

#include <cmath>
#include <format>
#include <stdexcept>
#include "tc/graphics.hpp"
#include "tc/misc.hpp"

namespace Tcg = Tc::Graphics;
namespace Tcw = Tc::Graphics::Widgets;

enum BinaryOp
{
	None,
	Add,
	Subtract,
	Multiply,
	Divide,
};

struct CalculatorLayer : Tcw::WidgetLayer
{
	bool ReloadQueued = false; //immediately calling 'Load' in button press handler will cause the subscription list that's currently being iterated to change since we're deleting old widgets, so that's why this exists

	double Value = 0.0;
	double PrevValue = 0.0;
	unsigned int DigitsAfterDecimal = 0;
	bool DecimalEntered = false;
	BinaryOp PrevOp = BinaryOp::None;

	Tcw::TextField* ValueField;
	Tcw::TextField* PrevValueField;

	//functions
	Tcw::Button* Clear;
	Tcw::Button* Refresh;
	Tcw::Button* SquareRoot;
	Tcw::Button* NaturalLog;
	Tcw::Button* Multiply;
	Tcw::Button* Divide;
	Tcw::Button* Add;
	Tcw::Button* Subtract;
	Tcw::Button* Equals;

	//digits
	Tcw::Button* Nine;
	Tcw::Button* Eight;
	Tcw::Button* Seven;
	Tcw::Button* Six;
	Tcw::Button* Five;
	Tcw::Button* Four;
	Tcw::Button* Three;
	Tcw::Button* Two;
	Tcw::Button* One;
	Tcw::Button* Zero;
	Tcw::Button* Decimal;

	CalculatorLayer() : WidgetLayer()
	{
		Load();
	}

	void Load()
	{
		LoadJson(Tc::Json::JsonFromFile("calc.json"));

		RESOLVE_WIDGETS(ValueField, PrevValueField, Clear, Refresh, SquareRoot, NaturalLog, Multiply, Divide, Add, Subtract, Equals, Nine, Eight, Seven, Six, Five, Four, Three, Two, One, Zero, Decimal);

		Clear->Handler = Refresh->Handler = SquareRoot->Handler = NaturalLog->Handler =
		Multiply->Handler = Divide->Handler = Add->Handler = Subtract->Handler =
		Equals->Handler = One->Handler = Two->Handler =
		Three->Handler = Four->Handler = Five->Handler =
		Six->Handler = Seven->Handler = Eight->Handler =
		Nine->Handler = Zero->Handler = Decimal->Handler = OnButtonPress;
	}

	static bool OnButtonPress(Tcg::MousePressEvent& ev, void* data)
	{
		Tcw::Button* button = reinterpret_cast<Tcw::Button*>(data);
		CalculatorLayer* parent = static_cast<CalculatorLayer*>(button->Parent);

		//ugly, I know
		if (button == parent->Clear)
		{
			if (!parent->Value)
			{
				parent->PrevValue = 0.0;
				parent->PrevOp = BinaryOp::None;
			}

			parent->ResetValue();
		}
		else if (button == parent->Refresh)
		{
			parent->ReloadQueued = true;
		}
		else if (button == parent->SquareRoot)
		{
			parent->SetValue(std::sqrt(parent->Value));
		}
		else if (button == parent->NaturalLog)
		{
			parent->SetValue(std::log(parent->Value));
		}
		else if (button == parent->Multiply)
		{
			parent->PerformBinaryOp(BinaryOp::Multiply);
		}
		else if (button == parent->Divide)
		{
			parent->PerformBinaryOp(BinaryOp::Divide);
		}
		else if (button == parent->Add)
		{
			parent->PerformBinaryOp(BinaryOp::Add);
		}
		else if (button == parent->Subtract)
		{
			parent->PerformBinaryOp(BinaryOp::Subtract);
		}
		else if (button == parent->Equals)
		{
			parent->PerformBinaryOp(BinaryOp::None);
			parent->SetValue(parent->PrevValue);
		}
		else if (button == parent->Nine)
		{
			parent->EnterDigit(9.0);
		}
		else if (button == parent->Eight)
		{
			parent->EnterDigit(8.0);
		}
		else if (button == parent->Seven)
		{
			parent->EnterDigit(7.0);
		}
		else if (button == parent->Six)
		{
			parent->EnterDigit(6.0);
		}
		else if (button == parent->Five)
		{
			parent->EnterDigit(5.0);
		}
		else if (button == parent->Four)
		{
			parent->EnterDigit(4.0);
		}
		else if (button == parent->Three)
		{
			parent->EnterDigit(3.0);
		}
		else if (button == parent->Two)
		{
			parent->EnterDigit(2.0);
		}
		else if (button == parent->One)
		{
			parent->EnterDigit(1.0);
		}
		else if (button == parent->Zero)
		{
			parent->EnterDigit(0.0);
		}
		else if (button == parent->Decimal)
		{
			parent->DecimalEntered = true;
		}

		parent->ValueField->Text = parent->DecimalEntered ? std::to_string(parent->Value) : std::to_string(static_cast<int>(parent->Value));

		char prevOpCh;
		switch (parent->PrevOp)
		{
			case BinaryOp::Add:
				prevOpCh = '+';
				break;
			case BinaryOp::Subtract:
				prevOpCh = '-';
				break;
			case BinaryOp::Multiply:
				prevOpCh = '*';
				break;
			case BinaryOp::Divide:
				prevOpCh = '/';
				break;
		}

		parent->PrevValueField->Text = parent->PrevOp == BinaryOp::None ? "" : std::format("{} {}", parent->PrevValue, prevOpCh);

		return true;
	}

	void PerformBinaryOp(BinaryOp op)
	{
		if (PrevOp == BinaryOp::None)
		{
			PrevValue = Value;
		}
		else
		{
			switch (PrevOp)
			{
				case BinaryOp::Add:
					PrevValue = PrevValue + Value;
					break;
				case BinaryOp::Subtract:
					PrevValue = PrevValue - Value;
					break;
				case BinaryOp::Multiply:
					PrevValue = PrevValue * Value;
					break;
				case BinaryOp::Divide:
					PrevValue = PrevValue / Value;
					break;
			}
		}

		ResetValue();
		PrevOp = op;
	}

	void EnterDigit(double digit)
	{
		if (DecimalEntered)
		{
			Value += digit / std::pow(10.0, (DigitsAfterDecimal + 1));
			DigitsAfterDecimal++;
		}
		else
		{
			Value = Value * 10.0 + digit;
		}
	}

	void SetValue(float value)
	{
		Value = value;
		double frac = Value - std::floor(Value);
		DecimalEntered = frac > 1E-6;
		DigitsAfterDecimal = frac ? std::ceil(-std::log10(frac)) : 0;
	}

	void ResetValue()
	{
		Value = 0.0;
		DigitsAfterDecimal = 0;
		DecimalEntered = false;
	}

	void Draw() override
	{
		WidgetLayer::Draw();

		if (ReloadQueued)
		{
			Load();
			ReloadQueued = false;
		}
	}

	~CalculatorLayer()
	{
		ClearWidgets(true);
	}
};

int main()
{
	Tcg::Initialize(300, 300, "Calculator", false, false);

	CalculatorLayer layer;
	Tcg::AddLayer(&layer);

	Tcg::UpdateLoop();
	Tcg::Shutdown();

	return 0;
}
