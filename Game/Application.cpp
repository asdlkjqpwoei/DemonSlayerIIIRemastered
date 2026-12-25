#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

void OfflineClientLogic::InitializeOfflineClient(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue OfflineClientLogic::UnavailableFifthValue(
	Engine& Runtime, GameValue Self, GameValue, GameValue, GameValue, GameValue, GameValue, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableFirstValue(
	Engine& Runtime, GameValue Self, GameValue, GameValue, GameValue, GameValue, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableFourthValue(
	Engine& Runtime, GameValue Self, GameValue, GameValue, GameValue, GameValue, GameValue, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableLabel(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableSecondValue(
	Engine& Runtime, GameValue Self, GameValue, GameValue, GameValue, GameValue, GameValue, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableText(Engine& Runtime, GameValue Self, GameValue InputText)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableThirdValue(
	Engine& Runtime, GameValue Self, GameValue, GameValue, GameValue, GameValue, GameValue, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableValue(Engine& Runtime, GameValue, GameValue)
{
	Frame Scope(Runtime, Kind::OfflineClient, __FUNCTION__);
	return 0;
}

void OfflineConnectionLogic::Close(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void OfflineConnectionLogic::InitializeOfflineConnection(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue OfflineConnectionLogic::NewMessage(Engine& Runtime, GameValue Self, GameValue InputText)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineConnectionLogic::NewMessage2(
	Engine& Runtime, GameValue Self, GameValue InputText, GameValue SecondaryText)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineConnectionLogic::NumberOfSegments(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineConnectionLogic::Receive(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

void OfflineConnectionLogic::Send(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void OfflineConnectionLogic::SetMessageListener(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue OfflineConnectionLogic::ToString(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineMessageLogic::GetAddress(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineMessageLogic::GetPayloadData(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineMessageLogic::GetPayloadText(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineMessageLogic::GetTimestamp(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

void OfflineMessageLogic::InitializeOfflineMessage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void OfflineMessageLogic::SetAddress(Engine& Runtime, GameValue Self, GameValue InputText)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void OfflineMessageLogic::SetPayloadData(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void OfflineMessageLogic::SetPayloadText(Engine& Runtime, GameValue Self, GameValue InputText)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue OfflineMessageLogic::ToString(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

void OfflineRequestLogic::BindApplication(Engine& Runtime, GameValue Self, GameValue Application)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void OfflineRequestLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::OfflineRequest, __FUNCTION__);
}

void OfflineRequestLogic::InitializeOfflineRequest(Engine& Runtime, GameValue Self, GameValue Application)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue OfflineRequestLogic::RequestState(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::OfflineRequest, __FUNCTION__);
	return 0;
}

void OfflineRequestLogic::ResetRequest(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue OfflineRequestLogic::UnavailableAlternateRange(Engine& Runtime, GameValue Self, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineRequestLogic::UnavailableBytes(Engine& Runtime, GameValue)
{
	Frame Scope(Runtime, Kind::OfflineRequest, __FUNCTION__);
	return 0;
}

GameValue OfflineRequestLogic::UnavailableFieldB(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::OfflineRequest, __FUNCTION__);
	return 0;
}

GameValue OfflineRequestLogic::UnavailableFieldC(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::OfflineRequest, __FUNCTION__);
	return 0;
}

GameValue OfflineRequestLogic::UnavailableFieldD(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::OfflineRequest, __FUNCTION__);
	return 0;
}

GameValue OfflineRequestLogic::UnavailableFieldE(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::OfflineRequest, __FUNCTION__);
	return 0;
}

GameValue OfflineRequestLogic::UnavailableList(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::OfflineRequest, __FUNCTION__);
	return 0;
}

GameValue OfflineRequestLogic::UnavailableName(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::OfflineRequest, __FUNCTION__);
	return 0;
}

GameValue OfflineRequestLogic::UnavailablePage(Engine& Runtime, GameValue)
{
	Frame Scope(Runtime, Kind::OfflineRequest, __FUNCTION__);
	return 0;
}

GameValue OfflineRequestLogic::UnavailablePageText(Engine& Runtime, GameValue, GameValue InputText)
{
	Frame Scope(Runtime, Kind::OfflineRequest, __FUNCTION__);
	return 0;
}

GameValue OfflineRequestLogic::UnavailableRange(Engine& Runtime, GameValue Self, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineRequestLogic::UnavailableStatus(Engine& Runtime, GameValue InputText)
{
	Frame Scope(Runtime, Kind::OfflineRequest, __FUNCTION__);
	return 0;
}

GameValue OfflineRequestLogic::UnavailableText(Engine& Runtime, GameValue InputText)
{
	Frame Scope(Runtime, Kind::OfflineRequest, __FUNCTION__);
	return 0;
}

GameValue OfflineRequestLogic::UnavailableTextPair(Engine& Runtime, GameValue InputText, GameValue SecondaryText)
{
	Frame Scope(Runtime, Kind::OfflineRequest, __FUNCTION__);
	return 0;
}

void SlayerAppLogic::DestroyApp(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void SlayerAppLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SlayerApp, __FUNCTION__);

	Runtime.SetStatic(
		Kind::SlayerApp, Shared::SlayerAppStringQQGameUrl, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
	Runtime.SetStatic(
		Kind::SlayerApp, Shared::SlayerAppStringTj1Url, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
	Runtime.SetStatic(
		Kind::SlayerApp, Shared::SlayerAppStringTj2Url, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
	Runtime.SetStatic(
		Kind::SlayerApp, Shared::SlayerAppStringTj3Url, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
}

void SlayerAppLogic::InitializeSlayerApp(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetStatic(Kind::SlayerApp,
		Shared::SlayerAppStringQQGameUrl,
		Runtime.ApplicationProperty(Self, Runtime.Intern(GameMessages::SlayerAppSetupLabel)));
	Runtime.SetStatic(Kind::SlayerApp,
		Shared::SlayerAppStringTj1Url,
		Runtime.ApplicationProperty(Self, Runtime.Intern(GameMessages::SlayerAppSetupLabel2)));
	Runtime.SetStatic(Kind::SlayerApp,
		Shared::SlayerAppStringTj2Url,
		Runtime.ApplicationProperty(Self, Runtime.Intern(GameMessages::SlayerAppSetupLabel3)));
	Runtime.SetStatic(Kind::SlayerApp,
		Shared::SlayerAppStringTj3Url,
		Runtime.ApplicationProperty(Self, Runtime.Intern(GameMessages::SlayerAppSetupLabel4)));
	const GameValue GameCanvas = Runtime.New(Kind::GameCanvas);
	GameCanvasLogic::InitializeGameCanvas(Runtime, GameCanvas, Self);
	Runtime.SetField(Self, FieldId::SlayerAppGameCanvas, GameCanvas);
	const GameValue DisplayGetDisplay = Runtime.DisplayDevice(Self);
	Runtime.SetCanvas(DisplayGetDisplay, Runtime.Field(Self, FieldId::SlayerAppGameCanvas));
}

void SlayerAppLogic::PauseApp(Engine& Runtime, GameValue Self)
{
	GameValue* Live[] = {&Self};
	Frame Scope(Runtime, Self, __FUNCTION__, Live);

	GameCanvasLogic::HideNotify(Runtime, Runtime.Field(Self, FieldId::SlayerAppGameCanvas));
}

void SlayerAppLogic::StartApp(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameCanvasLogic::ShowNotify(Runtime, Runtime.Field(Self, FieldId::SlayerAppGameCanvas));
}
