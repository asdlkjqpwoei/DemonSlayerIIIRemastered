#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

void GameSessionLogic::BuildEquipmentOrder(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Count = Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesItemChanges));
	Runtime.SetField(Self,
		FieldId::SessionTablesEquipmentMenuOrder,
		Runtime.Array(Kind::ArrayOfByte,
			IntMath::Add(Count, Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder)))));

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentMenuOrder));
		Index = IntMath::Add(Index, 1))
	{
		if (Index < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesItemChanges)))
		{
			const GameValue EquipmentMenuOrder = Runtime.Field(Self, FieldId::SessionTablesEquipmentMenuOrder);
			Runtime.SetAt(EquipmentMenuOrder,
				Index,
				int8_t(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesItemChanges), Index)));
		}
		else
		{
			const GameValue EquipmentMenuOrder = Runtime.Field(Self, FieldId::SessionTablesEquipmentMenuOrder);
			const GameValue EquipmentOrder = Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder);
			Runtime.SetAt(EquipmentMenuOrder,
				Index,
				int8_t(Runtime.At(EquipmentOrder,
					IntMath::Subtract(Index, Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesItemChanges))))));
		}
	}
}

void GameSessionLogic::HandleMenuKeys(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue InventoryChoices = Runtime.Field(Self, FieldId::SessionTablesInventoryChoices);

	if (Runtime.At(InventoryChoices, Runtime.Field(Self, FieldId::GameSessionActivePage)) == 27)
	{
		const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

		if (Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage)) == 1 &&
			Runtime.Field(Self, FieldId::GameSessionDialogState) == 0)
		{
			if (GameSessionLogic::IsHeld(Runtime, Self, -3) != 1 && GameSessionLogic::IsHeld(Runtime, Self, 52) != 1)
			{
				if (GameSessionLogic::IsHeld(Runtime, Self, -4) != 1 &&
					GameSessionLogic::IsHeld(Runtime, Self, 54) != 1)
				{
					if (GameSessionLogic::IsHeld(Runtime, Self, -1) != 1 &&
						GameSessionLogic::IsHeld(Runtime, Self, 50) != 1)
					{
						if (GameSessionLogic::IsHeld(Runtime, Self, -2) == 1 ||
							GameSessionLogic::IsHeld(Runtime, Self, 56) == 1)
						{
							GameSessionLogic::ClearKeys(Runtime, Self);

							if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8) > 1)
							{
								const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
								Runtime.SetAt(
									Counters, 8, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 8), 10))));

								if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8) < 1)
								{
									Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 8, int16_t(1));
								}
							}
						}
					}
					else
					{
						GameSessionLogic::ClearKeys(Runtime, Self);
						const GameValue StatChanges2 = Runtime.Field(Self, FieldId::SessionTablesStatChanges);
						const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
						const GameValue ActivePageEntry3 = Runtime.At(StatChanges2,
							Runtime.At(
								Runtime.At(
									Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage)), 0),
								0));
						const GameValue InventoryEntry =
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), ActivePageEntry3);
						const GameValue AdjustedInventoryEntry = IntMath::Add(
							InventoryEntry, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8));
						const GameValue InventoryEntry2 =
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 2) == 1 ? 999 : 10;

						if (AdjustedInventoryEntry < InventoryEntry2 &&
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8) < 99)
						{
							GameValue Index = 10;
							GameValue HandleMenuKeysSelection = 10;
							GameValue HandleMenuKeysSelection2 = 10;
							const GameValue InventoryEntry3 =
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), ActivePageEntry3);
							const GameValue AdjustedInventoryEntry2 = IntMath::Add(
								InventoryEntry3, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8));
							const GameValue InventoryEntry4 =
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 2) == 1 ? 999 : 10;

							if (AdjustedInventoryEntry2 < InventoryEntry4)
							{
								const GameValue InventoryEntry5 =
									Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), ActivePageEntry3);
								const GameValue AdjustedInventoryEntry3 = IntMath::Add(
									IntMath::Add(InventoryEntry5,
										Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8)),
									10);
								const GameValue InventoryEntry6 =
									Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 2) == 1 ? 999 : 10;

								if (AdjustedInventoryEntry3 > InventoryEntry6)
								{
									const GameValue InventoryEntry7 =
										Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 2) == 1 ? 999
																												 : 10;
									const GameValue InventoryEntry8 = Runtime.At(
										Runtime.Field(Self, FieldId::SessionTablesInventory), ActivePageEntry3);
									HandleMenuKeysSelection = IntMath::Subtract(InventoryEntry7,
										IntMath::Add(InventoryEntry8,
											Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8)));
								}
							}

							if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8) < 99 &&
								IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8), 10) >
									99)
							{
								HandleMenuKeysSelection2 = IntMath::Subtract(
									99, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8));
							}

							if (10 > HandleMenuKeysSelection)
							{
								Index = HandleMenuKeysSelection;
							}

							if (Index > HandleMenuKeysSelection2)
							{
								Index = HandleMenuKeysSelection2;
							}

							const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
							Runtime.SetAt(Counters, 8, int16_t(int16_t(IntMath::Add(Runtime.At(Counters, 8), Index))));
						}
					}
				}
				else
				{
					GameSessionLogic::ClearKeys(Runtime, Self);
					const GameValue StatChanges2 = Runtime.Field(Self, FieldId::SessionTablesStatChanges);
					const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue ActivePageEntry3 = Runtime.At(StatChanges2,
						Runtime.At(
							Runtime.At(
								Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage)), 0),
							0));
					const GameValue InventoryEntry =
						Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), ActivePageEntry3);
					const GameValue AdjustedInventoryEntry = IntMath::Add(
						InventoryEntry, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8));
					const GameValue InventoryEntry2 =
						Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 2) == 1 ? 999 : 10;

					if (AdjustedInventoryEntry < InventoryEntry2 &&
						Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8) < 99)
					{
						const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
						Runtime.SetAt(Counters, 8, int16_t(int16_t(IntMath::Add(Runtime.At(Counters, 8), 1))));
					}
				}
			}
			else
			{
				GameSessionLogic::ClearKeys(Runtime, Self);

				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8) > 1)
				{
					const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
					Runtime.SetAt(Counters, 8, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 8), 1))));
				}
			}
		}
	}

	const GameValue InventoryChoices2 = Runtime.Field(Self, FieldId::SessionTablesInventoryChoices);

	if (Runtime.At(InventoryChoices2, Runtime.Field(Self, FieldId::GameSessionActivePage)) == 28)
	{
		const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

		if (Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage)) == 1 &&
			Runtime.Field(Self, FieldId::GameSessionDialogState) == 0)
		{
			if (GameSessionLogic::IsHeld(Runtime, Self, -3) != 1 && GameSessionLogic::IsHeld(Runtime, Self, 52) != 1)
			{
				if (GameSessionLogic::IsHeld(Runtime, Self, -4) != 1 &&
					GameSessionLogic::IsHeld(Runtime, Self, 54) != 1)
				{
					if (GameSessionLogic::IsHeld(Runtime, Self, -1) != 1 &&
						GameSessionLogic::IsHeld(Runtime, Self, 50) != 1)
					{
						if (GameSessionLogic::IsHeld(Runtime, Self, -2) == 1 ||
							GameSessionLogic::IsHeld(Runtime, Self, 56) == 1)
						{
							GameSessionLogic::ClearKeys(Runtime, Self);

							if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8) > 10)
							{
								const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
								Runtime.SetAt(
									Counters, 8, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 8), 10))));
							}
							else
							{
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 8, int16_t(1));
							}
						}
					}
					else
					{
						GameSessionLogic::ClearKeys(Runtime, Self);
						const GameValue EquipmentMenuOrder2 =
							Runtime.Field(Self, FieldId::SessionTablesEquipmentMenuOrder);
						const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
						const GameValue ActivePageEntry4 = Runtime.At(EquipmentMenuOrder2,
							Runtime.At(
								Runtime.At(
									Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage)), 0),
								0));
						const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8);

						if (Counter <
							IntMath::Subtract(
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), ActivePageEntry4), 10))
						{
							const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
							Runtime.SetAt(Counters, 8, int16_t(int16_t(IntMath::Add(Runtime.At(Counters, 8), 10))));
						}
						else
						{
							const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
							Runtime.SetAt(Counters,
								8,
								int16_t(int16_t(Runtime.At(
									Runtime.Field(Self, FieldId::SessionTablesInventory), ActivePageEntry4))));
						}
					}
				}
				else
				{
					GameSessionLogic::ClearKeys(Runtime, Self);
					const GameValue EquipmentMenuOrder2 = Runtime.Field(Self, FieldId::SessionTablesEquipmentMenuOrder);
					const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue ActivePageEntry4 = Runtime.At(EquipmentMenuOrder2,
						Runtime.At(
							Runtime.At(
								Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage)), 0),
							0));
					const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8);

					if (Counter < Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), ActivePageEntry4))
					{
						const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
						Runtime.SetAt(Counters, 8, int16_t(int16_t(IntMath::Add(Runtime.At(Counters, 8), 1))));
					}
				}
			}
			else
			{
				GameSessionLogic::ClearKeys(Runtime, Self);

				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8) > 1)
				{
					const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
					Runtime.SetAt(Counters, 8, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 8), 1))));
				}
			}
		}
	}

	if (GameSessionLogic::IsHeld(Runtime, Self, -6) != 1 && GameSessionLogic::IsHeld(Runtime, Self, -5) != 1 &&
		GameSessionLogic::IsHeld(Runtime, Self, 53) != 1)
	{
		if (GameSessionLogic::IsHeld(Runtime, Self, -7) == 1 || GameSessionLogic::IsHeld(Runtime, Self, -11) == 1)
		{
			GameSessionLogic::SetKeyState(Runtime, Self, -7, 0);
			GameSessionLogic::SetKeyState(Runtime, Self, -11, 0);
			const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

			switch (int(Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage))))
			{
				case 0:
				{
					if (Runtime.Field(Self, FieldId::GameSessionDialogState) == 0)
					{
						DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
						DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
						GameSessionLogic::PlayMusic(Runtime,
							Self,
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 0), 0),
							-1);
						Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
					}
					else
					{
						Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
						const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
						Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(0));
					}

					break;
				}
				case 1:
				{
					Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
					const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(0));
					break;
				}
				case 2:
				{
					Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
					const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(0));
					break;
				}
				default:
				{
					break;
				}
			}
		}
	}
	else
	{
		GameSessionLogic::ClearKeys(Runtime, Self);
		const GameValue InventoryChoices4 = Runtime.Field(Self, FieldId::SessionTablesInventoryChoices);

		switch (int(Runtime.At(InventoryChoices4, Runtime.Field(Self, FieldId::GameSessionActivePage))))
		{
			case 27:
			{
				const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

				switch (int(Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage))))
				{
					case 0:
					{
						if (Runtime.Field(Self, FieldId::GameSessionDialogState) == 0)
						{
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 8, int16_t(1));
							const GameValue StatChanges2 = Runtime.Field(Self, FieldId::SessionTablesStatChanges);
							const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);

							if (Runtime.At(StatChanges2,
									Runtime.At(Runtime.At(Runtime.At(MenuSelections,
															  Runtime.Field(Self, FieldId::GameSessionActivePage)),
												   0),
										0)) >= 0)
							{
								const GameValue StatChanges3 = Runtime.Field(Self, FieldId::SessionTablesStatChanges);
								const GameValue MenuSelections2 =
									Runtime.Field(Self, FieldId::GameSessionMenuSelections);

								if (Runtime.At(StatChanges3,
										Runtime.At(Runtime.At(Runtime.At(MenuSelections2,
																  Runtime.Field(Self, FieldId::GameSessionActivePage)),
													   0),
											0)) <= 2)
								{
									const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
									const GameValue StatChanges4 =
										Runtime.Field(Self, FieldId::SessionTablesStatChanges);
									const GameValue MenuSelections3 =
										Runtime.Field(Self, FieldId::GameSessionMenuSelections);

									if (Runtime.At(Inventory,
											Runtime.At(StatChanges4,
												Runtime.At(
													Runtime.At(Runtime.At(MenuSelections3,
																   Runtime.Field(Self, FieldId::GameSessionActivePage)),
														0),
													0))) > 0)
									{
										const GameValue MenuLayers2 =
											Runtime.Field(Self, FieldId::GameSessionMenuLayers);
										Runtime.SetAt(MenuLayers2,
											Runtime.Field(Self, FieldId::GameSessionActivePage),
											int8_t(3));
										Runtime.SetField(Self, FieldId::GameSessionDialogState, 4);

										if (GameSessionLogic::IsHeld(Runtime, Self, 48) != 1)
										{
											return;
										}

										GameSessionLogic::SetKeyState(Runtime, Self, 48, 0);
										const GameValue MenuLayers3 =
											Runtime.Field(Self, FieldId::GameSessionMenuLayers);

										switch (int(Runtime.At(
											MenuLayers3, Runtime.Field(Self, FieldId::GameSessionActivePage))))
										{
											case 0:
											{
												if (Runtime.Field(Self, FieldId::GameSessionDialogState) != 0)
												{
													return;
												}

												const GameValue InventoryChoices3 =
													Runtime.Field(Self, FieldId::SessionTablesInventoryChoices);

												if (Runtime.At(InventoryChoices3,
														Runtime.Field(Self, FieldId::GameSessionActivePage)) != 27)
												{
													return;
												}

												if (Runtime.Field(Self, FieldId::GameSessionDialogState) != 0)
												{
													return;
												}

												GameSessionLogic::GrantBonus(Runtime, Self, 1);
												return;
											}
											default:
											{
												return;
											}
										}
									}
								}
							}

							const GameValue HeroEntry = Runtime.At(
								Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet),
								0);
							const GameValue StatChanges5 = Runtime.Field(Self, FieldId::SessionTablesStatChanges);
							const GameValue MenuSelections4 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							const GameValue ActivePageEntry3 = Runtime.At(StatChanges5,
								Runtime.At(Runtime.At(Runtime.At(MenuSelections4,
														  Runtime.Field(Self, FieldId::GameSessionActivePage)),
											   0),
									0));

							if (HeroEntry < GameSessionLogic::ItemValue(Runtime,
												Self,
												ActivePageEntry3,
												Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8)))
							{
								const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
								Runtime.SetAt(
									MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(3));
								Runtime.SetField(Self, FieldId::GameSessionDialogState, 1);
							}
							else
							{
								const GameValue StatChanges3 = Runtime.Field(Self, FieldId::SessionTablesStatChanges);
								const GameValue MenuSelections2 =
									Runtime.Field(Self, FieldId::GameSessionMenuSelections);

								if (Runtime.At(StatChanges3,
										Runtime.At(Runtime.At(Runtime.At(MenuSelections2,
																  Runtime.Field(Self, FieldId::GameSessionActivePage)),
													   0),
											0)) > 17)
								{
									const GameValue StatChanges4 =
										Runtime.Field(Self, FieldId::SessionTablesStatChanges);
									const GameValue MenuSelections3 =
										Runtime.Field(Self, FieldId::GameSessionMenuSelections);

									if (Runtime.At(StatChanges4,
											Runtime.At(
												Runtime.At(Runtime.At(MenuSelections3,
															   Runtime.Field(Self, FieldId::GameSessionActivePage)),
													0),
												0)) < 18 ||
										Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder)) < 30)
									{
										const GameValue StatChanges6 =
											Runtime.Field(Self, FieldId::SessionTablesStatChanges);
										const GameValue MenuSelections5 =
											Runtime.Field(Self, FieldId::GameSessionMenuSelections);

										if (Runtime.At(StatChanges6,
												Runtime.At(
													Runtime.At(Runtime.At(MenuSelections5,
																   Runtime.Field(Self, FieldId::GameSessionActivePage)),
														0),
													0)) >= 8)
										{
											const GameValue StatChanges7 =
												Runtime.Field(Self, FieldId::SessionTablesStatChanges);
											const GameValue MenuSelections6 =
												Runtime.Field(Self, FieldId::GameSessionMenuSelections);

											if (Runtime.At(StatChanges7,
													Runtime.At(Runtime.At(Runtime.At(MenuSelections6,
																			  Runtime.Field(Self,
																				  FieldId::GameSessionActivePage)),
																   0),
														0)) <= 17)
											{
												const GameValue MenuLayers2 =
													Runtime.Field(Self, FieldId::GameSessionMenuLayers);
												Runtime.SetAt(MenuLayers2,
													Runtime.Field(Self, FieldId::GameSessionActivePage),
													int8_t(1));
												Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
											}
											else
											{
												const GameValue Wallet =
													Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														FieldId::HeroStatsWallet);
												const GameValue StatChanges8 =
													Runtime.Field(Self, FieldId::SessionTablesStatChanges);
												const GameValue MenuSelections7 =
													Runtime.Field(Self, FieldId::GameSessionMenuSelections);
												const GameValue ActivePageEntry5 = Runtime.At(StatChanges8,
													Runtime.At(Runtime.At(Runtime.At(MenuSelections7,
																			  Runtime.Field(Self,
																				  FieldId::GameSessionActivePage)),
																   0),
														0));
												Runtime.SetAt(Wallet,
													1,
													GameSessionLogic::ItemValue(Runtime,
														Self,
														ActivePageEntry5,
														Runtime.At(
															Runtime.Field(Self, FieldId::SessionTablesCounters), 8)));
												const GameValue MenuLayers2 =
													Runtime.Field(Self, FieldId::GameSessionMenuLayers);
												Runtime.SetAt(MenuLayers2,
													Runtime.Field(Self, FieldId::GameSessionActivePage),
													int8_t(2));
												Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
											}
										}
										else
										{
											const GameValue Wallet =
												Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													FieldId::HeroStatsWallet);
											const GameValue StatChanges7 =
												Runtime.Field(Self, FieldId::SessionTablesStatChanges);
											const GameValue MenuSelections6 =
												Runtime.Field(Self, FieldId::GameSessionMenuSelections);
											const GameValue ActivePageEntry5 = Runtime.At(StatChanges7,
												Runtime.At(
													Runtime.At(Runtime.At(MenuSelections6,
																   Runtime.Field(Self, FieldId::GameSessionActivePage)),
														0),
													0));
											Runtime.SetAt(Wallet,
												1,
												GameSessionLogic::ItemValue(Runtime,
													Self,
													ActivePageEntry5,
													Runtime.At(
														Runtime.Field(Self, FieldId::SessionTablesCounters), 8)));
											const GameValue MenuLayers2 =
												Runtime.Field(Self, FieldId::GameSessionMenuLayers);
											Runtime.SetAt(MenuLayers2,
												Runtime.Field(Self, FieldId::GameSessionActivePage),
												int8_t(2));
											Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
										}
									}
									else
									{
										const GameValue MenuLayers2 =
											Runtime.Field(Self, FieldId::GameSessionMenuLayers);
										Runtime.SetAt(MenuLayers2,
											Runtime.Field(Self, FieldId::GameSessionActivePage),
											int8_t(3));
										Runtime.SetField(Self, FieldId::GameSessionDialogState, 2);
									}
								}
								else
								{
									const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
									const GameValue StatChanges4 =
										Runtime.Field(Self, FieldId::SessionTablesStatChanges);
									const GameValue MenuSelections3 =
										Runtime.Field(Self, FieldId::GameSessionMenuSelections);
									const GameValue InventoryEntry = Runtime.At(Inventory,
										Runtime.At(StatChanges4,
											Runtime.At(
												Runtime.At(Runtime.At(MenuSelections3,
															   Runtime.Field(Self, FieldId::GameSessionActivePage)),
													0),
												0)));
									const GameValue InventoryEntry2 =
										Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 2) == 1 ? 999
																												 : 10;

									if (InventoryEntry >= InventoryEntry2)
									{
										const GameValue MenuLayers2 =
											Runtime.Field(Self, FieldId::GameSessionMenuLayers);
										Runtime.SetAt(MenuLayers2,
											Runtime.Field(Self, FieldId::GameSessionActivePage),
											int8_t(3));
										Runtime.SetField(Self, FieldId::GameSessionDialogState, 2);
									}
									else
									{
										const GameValue StatChanges6 =
											Runtime.Field(Self, FieldId::SessionTablesStatChanges);
										const GameValue MenuSelections5 =
											Runtime.Field(Self, FieldId::GameSessionMenuSelections);

										if (Runtime.At(StatChanges6,
												Runtime.At(
													Runtime.At(Runtime.At(MenuSelections5,
																   Runtime.Field(Self, FieldId::GameSessionActivePage)),
														0),
													0)) < 18 ||
											Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder)) <
												30)
										{
											const GameValue StatChanges7 =
												Runtime.Field(Self, FieldId::SessionTablesStatChanges);
											const GameValue MenuSelections6 =
												Runtime.Field(Self, FieldId::GameSessionMenuSelections);

											if (Runtime.At(StatChanges7,
													Runtime.At(Runtime.At(Runtime.At(MenuSelections6,
																			  Runtime.Field(Self,
																				  FieldId::GameSessionActivePage)),
																   0),
														0)) >= 8)
											{
												const GameValue StatChanges8 =
													Runtime.Field(Self, FieldId::SessionTablesStatChanges);
												const GameValue MenuSelections7 =
													Runtime.Field(Self, FieldId::GameSessionMenuSelections);

												if (Runtime.At(StatChanges8,
														Runtime.At(Runtime.At(Runtime.At(MenuSelections7,
																				  Runtime.Field(Self,
																					  FieldId::GameSessionActivePage)),
																	   0),
															0)) <= 17)
												{
													const GameValue MenuLayers2 =
														Runtime.Field(Self, FieldId::GameSessionMenuLayers);
													Runtime.SetAt(MenuLayers2,
														Runtime.Field(Self, FieldId::GameSessionActivePage),
														int8_t(1));
													Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
												}
												else
												{
													const GameValue Wallet =
														Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
															FieldId::HeroStatsWallet);
													const GameValue StatChanges =
														Runtime.Field(Self, FieldId::SessionTablesStatChanges);
													const GameValue MenuSelections8 =
														Runtime.Field(Self, FieldId::GameSessionMenuSelections);
													const GameValue ActivePageEntry5 = Runtime.At(StatChanges,
														Runtime.At(Runtime.At(Runtime.At(MenuSelections8,
																				  Runtime.Field(Self,
																					  FieldId::GameSessionActivePage)),
																	   0),
															0));
													Runtime.SetAt(Wallet,
														1,
														GameSessionLogic::ItemValue(Runtime,
															Self,
															ActivePageEntry5,
															Runtime.At(
																Runtime.Field(Self, FieldId::SessionTablesCounters),
																8)));
													const GameValue MenuLayers2 =
														Runtime.Field(Self, FieldId::GameSessionMenuLayers);
													Runtime.SetAt(MenuLayers2,
														Runtime.Field(Self, FieldId::GameSessionActivePage),
														int8_t(2));
													Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
												}
											}
											else
											{
												const GameValue Wallet =
													Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														FieldId::HeroStatsWallet);
												const GameValue StatChanges8 =
													Runtime.Field(Self, FieldId::SessionTablesStatChanges);
												const GameValue MenuSelections7 =
													Runtime.Field(Self, FieldId::GameSessionMenuSelections);
												const GameValue ActivePageEntry5 = Runtime.At(StatChanges8,
													Runtime.At(Runtime.At(Runtime.At(MenuSelections7,
																			  Runtime.Field(Self,
																				  FieldId::GameSessionActivePage)),
																   0),
														0));
												Runtime.SetAt(Wallet,
													1,
													GameSessionLogic::ItemValue(Runtime,
														Self,
														ActivePageEntry5,
														Runtime.At(
															Runtime.Field(Self, FieldId::SessionTablesCounters), 8)));
												const GameValue MenuLayers2 =
													Runtime.Field(Self, FieldId::GameSessionMenuLayers);
												Runtime.SetAt(MenuLayers2,
													Runtime.Field(Self, FieldId::GameSessionActivePage),
													int8_t(2));
												Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
											}
										}
										else
										{
											const GameValue MenuLayers2 =
												Runtime.Field(Self, FieldId::GameSessionMenuLayers);
											Runtime.SetAt(MenuLayers2,
												Runtime.Field(Self, FieldId::GameSessionActivePage),
												int8_t(3));
											Runtime.SetField(Self, FieldId::GameSessionDialogState, 2);
										}
									}
								}
							}
						}
						else
						{
							if (Runtime.Field(Self, FieldId::GameSessionDialogState) == 1 ||
								Runtime.Field(Self, FieldId::GameSessionDialogState) == 2)
							{
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 8, int16_t(1));
								const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
								Runtime.SetAt(
									MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(2));
								Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
							}
						}

						break;
					}
					case 1:
					{
						if (Runtime.Field(Self, FieldId::GameSessionDialogState) == 0)
						{
							const GameValue Wallet =
								Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet);
							const GameValue StatChanges2 = Runtime.Field(Self, FieldId::SessionTablesStatChanges);
							const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							const GameValue ActivePageEntry3 = Runtime.At(StatChanges2,
								Runtime.At(Runtime.At(Runtime.At(MenuSelections,
														  Runtime.Field(Self, FieldId::GameSessionActivePage)),
											   0),
									0));
							Runtime.SetAt(Wallet,
								1,
								GameSessionLogic::ItemValue(Runtime,
									Self,
									ActivePageEntry3,
									Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8)));
							const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
							Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(2));
							Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
						}

						break;
					}
					case 2:
					{
						const GameValue HeroEntry = Runtime.At(
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet), 0);
						const GameValue StatChanges2 = Runtime.Field(Self, FieldId::SessionTablesStatChanges);
						const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
						const GameValue ActivePageEntry3 = Runtime.At(StatChanges2,
							Runtime.At(
								Runtime.At(
									Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage)), 0),
								0));

						if (HeroEntry < GameSessionLogic::ItemValue(Runtime,
											Self,
											ActivePageEntry3,
											Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8)))
						{
							const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
							Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(3));
							Runtime.SetField(Self, FieldId::GameSessionDialogState, 1);
						}
						else
						{
							const GameValue Wallet =
								Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet);
							const GameValue WalletEntry = Runtime.At(Wallet, 0);
							Runtime.SetAt(Wallet,
								0,
								IntMath::Subtract(WalletEntry,
									Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												   FieldId::HeroStatsWallet),
										1)));
							const GameValue StatChanges3 = Runtime.Field(Self, FieldId::SessionTablesStatChanges);
							const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);

							if (Runtime.At(StatChanges3,
									Runtime.At(Runtime.At(Runtime.At(MenuSelections2,
															  Runtime.Field(Self, FieldId::GameSessionActivePage)),
												   0),
										0)) >= 3)
							{
								const GameValue StatChanges4 = Runtime.Field(Self, FieldId::SessionTablesStatChanges);
								const GameValue MenuSelections3 =
									Runtime.Field(Self, FieldId::GameSessionMenuSelections);

								if (Runtime.At(StatChanges4,
										Runtime.At(Runtime.At(Runtime.At(MenuSelections3,
																  Runtime.Field(Self, FieldId::GameSessionActivePage)),
													   0),
											0)) <= 7)
								{
									const GameValue EquipmentValues =
										Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
									const GameValue StatChanges5 =
										Runtime.Field(Self, FieldId::SessionTablesStatChanges);
									const GameValue MenuSelections4 =
										Runtime.Field(Self, FieldId::GameSessionMenuSelections);
									const GameValue ActivePageEntry6 = IntMath::Add(11,
										IntMath::Subtract(
											Runtime.At(StatChanges5,
												Runtime.At(
													Runtime.At(Runtime.At(MenuSelections4,
																   Runtime.Field(Self, FieldId::GameSessionActivePage)),
														0),
													0)),
											3));
									Runtime.SetAt(EquipmentValues,
										ActivePageEntry6,
										IntMath::Add(Runtime.At(EquipmentValues, ActivePageEntry6), 1));
									const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
									Runtime.SetAt(
										MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(3));
									Runtime.SetField(Self, FieldId::GameSessionDialogState, 3);
								}
								else
								{
									const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
									Runtime.SetAt(
										MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(3));
									Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
								}
							}
							else
							{
								const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
								Runtime.SetAt(
									MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(3));
								Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
							}

							const GameValue StatChanges6 = Runtime.Field(Self, FieldId::SessionTablesStatChanges);
							const GameValue MenuSelections5 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							const GameValue ActivePageEntry5 = Runtime.At(StatChanges6,
								Runtime.At(Runtime.At(Runtime.At(MenuSelections5,
														  Runtime.Field(Self, FieldId::GameSessionActivePage)),
											   0),
									0));
							GameSessionLogic::UpdateInventoryOrder(Runtime,
								Self,
								ActivePageEntry5,
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8),
								0);
							const GameValue StatChanges7 = Runtime.Field(Self, FieldId::SessionTablesStatChanges);
							const GameValue MenuSelections6 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);

							if (Runtime.At(StatChanges7,
									Runtime.At(Runtime.At(Runtime.At(MenuSelections6,
															  Runtime.Field(Self, FieldId::GameSessionActivePage)),
												   0),
										0)) >= 18)
							{
								const GameValue StatChanges4 = Runtime.Field(Self, FieldId::SessionTablesStatChanges);
								const GameValue MenuSelections3 =
									Runtime.Field(Self, FieldId::GameSessionMenuSelections);

								if (Runtime.At(StatChanges4,
										Runtime.At(Runtime.At(Runtime.At(MenuSelections3,
																  Runtime.Field(Self, FieldId::GameSessionActivePage)),
													   0),
											0)) <= 27)
								{
									const GameValue EnchantmentValues =
										Runtime.Field(Self, FieldId::SessionTablesEnchantmentValues);
									const GameValue Counter =
										Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 12);
									const GameValue EquipmentRows =
										Runtime.Field(Self, FieldId::SessionTablesEquipmentRows);
									const GameValue UpgradeRows2 =
										Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
									Runtime.SetAt(EnchantmentValues,
										Counter,
										Runtime.At(Runtime.At(EquipmentRows,
													   Runtime.At(Runtime.At(UpgradeRows2,
																	  Runtime.At(Runtime.Field(Self,
																					 FieldId::SessionTablesCounters),
																		  12)),
														   1)),
											0));
								}
							}
						}

						break;
					}
					case 3:
					{
						if (Runtime.Field(Self, FieldId::GameSessionDialogState) == 1)
						{
							GameSessionLogic::GrantBonus(Runtime, Self, 1);
						}

						Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
						const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
						Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(0));
						break;
					}
					default:
					{
						break;
					}
				}

				break;
			}
			case 28:
			{
				const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

				switch (int(Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage))))
				{
					case 0:
					{
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 8, int16_t(1));
						const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
						const GameValue ActivePageEntry = Runtime.At(
							Runtime.At(
								Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage)), 0),
							0);

						if (ActivePageEntry < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesItemChanges)))
						{
							const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
							const GameValue ItemChanges = Runtime.Field(Self, FieldId::SessionTablesItemChanges);
							const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);

							if (Runtime.At(Inventory,
									Runtime.At(ItemChanges,
										Runtime.At(Runtime.At(Runtime.At(MenuSelections2,
																  Runtime.Field(Self, FieldId::GameSessionActivePage)),
													   0),
											0))) == 1)
							{
								const GameValue Wallet = Runtime.Field(
									Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet);
								const GameValue EquipmentMenuOrder2 =
									Runtime.Field(Self, FieldId::SessionTablesEquipmentMenuOrder);
								const GameValue MenuSelections3 =
									Runtime.Field(Self, FieldId::GameSessionMenuSelections);
								const GameValue ActivePageEntry4 = Runtime.At(EquipmentMenuOrder2,
									Runtime.At(Runtime.At(Runtime.At(MenuSelections3,
															  Runtime.Field(Self, FieldId::GameSessionActivePage)),
												   0),
										0));
								Runtime.SetAt(Wallet,
									1,
									GameSessionLogic::SellPrice(Runtime,
										Self,
										0,
										ActivePageEntry4,
										Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8)));
								const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
								Runtime.SetAt(
									MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(2));
								Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
							}
							else
							{
								const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
								Runtime.SetAt(
									MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(1));
								Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
							}
						}
						else
						{
							const GameValue Hero = Runtime.Field(
								Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory);
							const GameValue EquipmentMenuOrder2 =
								Runtime.Field(Self, FieldId::SessionTablesEquipmentMenuOrder);
							const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);

							if (Hero !=
								Runtime.At(EquipmentMenuOrder2,
									Runtime.At(Runtime.At(Runtime.At(MenuSelections2,
															  Runtime.Field(Self, FieldId::GameSessionActivePage)),
												   0),
										0)))
							{
								const GameValue Wallet = Runtime.Field(
									Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet);
								const GameValue EquipmentMenuOrder3 =
									Runtime.Field(Self, FieldId::SessionTablesEquipmentMenuOrder);
								const GameValue MenuSelections3 =
									Runtime.Field(Self, FieldId::GameSessionMenuSelections);
								const GameValue ActivePageEntry4 = Runtime.At(EquipmentMenuOrder3,
									Runtime.At(Runtime.At(Runtime.At(MenuSelections3,
															  Runtime.Field(Self, FieldId::GameSessionActivePage)),
												   0),
										0));
								Runtime.SetAt(Wallet,
									1,
									GameSessionLogic::SellPrice(Runtime,
										Self,
										1,
										ActivePageEntry4,
										Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8)));
								const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
								Runtime.SetAt(
									MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(2));
								Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
							}
							else
							{
								const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
								Runtime.SetAt(
									MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(3));
								Runtime.SetField(Self, FieldId::GameSessionDialogState, 1);
							}
						}

						break;
					}
					case 1:
					{
						if (Runtime.Field(Self, FieldId::GameSessionDialogState) == 0)
						{
							const GameValue Wallet =
								Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet);
							const GameValue EquipmentMenuOrder2 =
								Runtime.Field(Self, FieldId::SessionTablesEquipmentMenuOrder);
							const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							const GameValue ActivePageEntry4 = Runtime.At(EquipmentMenuOrder2,
								Runtime.At(Runtime.At(Runtime.At(MenuSelections,
														  Runtime.Field(Self, FieldId::GameSessionActivePage)),
											   0),
									0));
							Runtime.SetAt(Wallet,
								1,
								GameSessionLogic::SellPrice(Runtime,
									Self,
									0,
									ActivePageEntry4,
									Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8)));
							const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
							Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(2));
						}

						break;
					}
					case 2:
					{
						const GameValue Wallet =
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet);
						const GameValue WalletEntry = Runtime.At(Wallet, 0);
						Runtime.SetAt(Wallet,
							0,
							IntMath::Add(WalletEntry,
								Runtime.At(Runtime.Field(
											   Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet),
									1)));
						const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
						const GameValue ActivePageEntry = Runtime.At(
							Runtime.At(
								Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage)), 0),
							0);

						if (ActivePageEntry < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesItemChanges)))
						{
							const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
							const GameValue EquipmentMenuOrder2 =
								Runtime.Field(Self, FieldId::SessionTablesEquipmentMenuOrder);
							const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							const GameValue ActivePageEntry4 = Runtime.At(EquipmentMenuOrder2,
								Runtime.At(Runtime.At(Runtime.At(MenuSelections2,
														  Runtime.Field(Self, FieldId::GameSessionActivePage)),
											   0),
									0));
							const GameValue InventoryEntry = Runtime.At(Inventory, ActivePageEntry4);
							Runtime.SetAt(Inventory,
								ActivePageEntry4,
								IntMath::Subtract(InventoryEntry,
									Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 8)));
							const GameValue Inventory2 = Runtime.Field(Self, FieldId::SessionTablesInventory);
							const GameValue EquipmentMenuOrder3 =
								Runtime.Field(Self, FieldId::SessionTablesEquipmentMenuOrder);
							const GameValue MenuSelections3 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);

							if (Runtime.At(Inventory2,
									Runtime.At(EquipmentMenuOrder3,
										Runtime.At(Runtime.At(Runtime.At(MenuSelections3,
																  Runtime.Field(Self, FieldId::GameSessionActivePage)),
													   0),
											0))) == 0)
							{
								const GameValue ItemChanges = Runtime.Field(Self, FieldId::SessionTablesItemChanges);
								const GameValue EquipmentMenuOrder =
									Runtime.Field(Self, FieldId::SessionTablesEquipmentMenuOrder);
								const GameValue MenuSelections4 =
									Runtime.Field(Self, FieldId::GameSessionMenuSelections);
								Runtime.SetField(Self,
									FieldId::SessionTablesItemChanges,
									GameSessionLogic::InsertByte(Runtime,
										Self,
										ItemChanges,
										Runtime.At(EquipmentMenuOrder,
											Runtime.At(
												Runtime.At(Runtime.At(MenuSelections4,
															   Runtime.Field(Self, FieldId::GameSessionActivePage)),
													0),
												0)),
										0,
										0));
							}
						}
						else
						{
							const GameValue EquipmentOrder = Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder);
							const GameValue UpgradeRows2 = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
							const GameValue EquipmentMenuOrder2 =
								Runtime.Field(Self, FieldId::SessionTablesEquipmentMenuOrder);
							const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							Runtime.SetField(Self,
								FieldId::SessionTablesEquipmentOrder,
								GameSessionLogic::ReorderInventory(Runtime,
									Self,
									EquipmentOrder,
									UpgradeRows2,
									0,
									Runtime.At(EquipmentMenuOrder2,
										Runtime.At(Runtime.At(Runtime.At(MenuSelections2,
																  Runtime.Field(Self, FieldId::GameSessionActivePage)),
													   0),
											0))));

							for (GameValue Index = 18; Index <= 27; Index = IntMath::Add(Index, 1))
							{
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesInventory), Index, 0);
							}

							for (GameValue EquipmentOrderIndex = 0; EquipmentOrderIndex <
								Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder));
								EquipmentOrderIndex = IntMath::Add(EquipmentOrderIndex, 1))
							{
								const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
								const GameValue UpgradeRows = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
								const GameValue EquipmentOrderEntry = IntMath::Add(18,
									Runtime.At(Runtime.At(UpgradeRows,
												   Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder),
													   EquipmentOrderIndex)),
										1));
								Runtime.SetAt(Inventory,
									EquipmentOrderEntry,
									IntMath::Add(Runtime.At(Inventory, EquipmentOrderEntry), 1));
							}
						}

						GameSessionLogic::BuildEquipmentOrder(Runtime, Self);
						const GameValue MenuSelections5 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
						const GameValue ActivePageEntry2 = Runtime.At(
							Runtime.At(
								Runtime.At(MenuSelections5, Runtime.Field(Self, FieldId::GameSessionActivePage)), 0),
							0);

						if (ActivePageEntry2 >=
							Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentMenuOrder)))
						{
							const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							Runtime.SetAt(Runtime.At(Runtime.At(MenuSelections2,
														 Runtime.Field(Self, FieldId::GameSessionActivePage)),
											  0),
								0,
								int8_t(0));
							const GameValue MenuSelections3 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							Runtime.SetAt(Runtime.At(Runtime.At(MenuSelections3,
														 Runtime.Field(Self, FieldId::GameSessionActivePage)),
											  0),
								1,
								int8_t(0));
							const GameValue MenuSelections4 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							Runtime.SetAt(Runtime.At(Runtime.At(MenuSelections4,
														 Runtime.Field(Self, FieldId::GameSessionActivePage)),
											  0),
								2,
								int8_t(0));
						}

						const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
						Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(3));
						Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
						break;
					}
					case 3:
					{
						Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
						const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
						Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(0));
						break;
					}
					default:
					{
						break;
					}
				}

				break;
			}
			default:
			{
				break;
			}
		}
	}

	if (GameSessionLogic::IsHeld(Runtime, Self, 48) != 1)
	{
		return;
	}

	GameSessionLogic::SetKeyState(Runtime, Self, 48, 0);
	const GameValue MenuLayers4 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

	switch (int(Runtime.At(MenuLayers4, Runtime.Field(Self, FieldId::GameSessionActivePage))))
	{
		case 0:
		{
			if (Runtime.Field(Self, FieldId::GameSessionDialogState) != 0)
			{
				return;
			}

			const GameValue InventoryChoices4 = Runtime.Field(Self, FieldId::SessionTablesInventoryChoices);

			if (Runtime.At(InventoryChoices4, Runtime.Field(Self, FieldId::GameSessionActivePage)) != 27)
			{
				return;
			}

			if (Runtime.Field(Self, FieldId::GameSessionDialogState) != 0)
			{
				return;
			}

			GameSessionLogic::GrantBonus(Runtime, Self, 1);
			return;
		}
		default:
		{
			return;
		}
	}
}

void GameSessionLogic::HandleStageInput(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) <= 0)
	{
		return;
	}

	if (GameSessionLogic::IsHeld(Runtime, Self, 53) == 1 || GameSessionLogic::IsHeld(Runtime, Self, -5) == 1 ||
		GameSessionLogic::IsHeld(Runtime, Self, -6) == 1 || GameSessionLogic::IsHeld(Runtime, Self, -7) == 1)
	{
		const GameValue MapObjects6 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

		if (Runtime.At(Runtime.At(MapObjects6, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0)),
				1) != 9)
		{
			GameSessionLogic::SetKeyState(Runtime, Self, 53, 0);
			GameSessionLogic::SetKeyState(Runtime, Self, -5, 0);
			GameSessionLogic::SetKeyState(Runtime, Self, -6, 0);
			GameSessionLogic::SetKeyState(Runtime, Self, -7, 0);
		}

		const GameValue MapObjects = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

		const int MessageType = int(Runtime.At(
			Runtime.At(MapObjects, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0)), 1));

		if (MessageType == 2 || MessageType == 3 || MessageType == 4 || MessageType == 5 || MessageType == 6)
		{
			const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
			Runtime.SetAt(Counters, 43, int16_t(int16_t(IntMath::Add(Runtime.At(Counters, 43), 1))));
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 43);
			const GameValue MenuText = Runtime.Field(Self, FieldId::SessionResourcesMenuText);
			const GameValue MapObjects7 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);
			const GameValue MenuTextEntry = Runtime.At(MenuText,
				IntMath::Add(IntMath::Subtract(
								 Runtime.At(Runtime.At(MapObjects7,
												Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0)),
									 1),
								 2),
					4));
			const GameValue MapObjects3 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

			if (Counter >= Runtime.Length(Runtime.At(MenuTextEntry,
							   Runtime.At(Runtime.At(MapObjects3,
											  Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0)),
								   2))))
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 43, int16_t(0));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(0));
			}
			else
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 47, int16_t(0));
				GameSessionLogic::ConfigureStageMarker(Runtime, Self);
				const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
				const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
				GameSessionLogic::ConfigureStageObject(Runtime,
					Self,
					InventoryObject,
					9,
					9,
					Counter2,
					Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
					1,
					27,
					1,
					1,
					-1,
					2,
					1);
			}
		}
		else
		{
			switch (MessageType)
			{
				case 1:
				{
					const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
					Runtime.SetAt(Counters, 43, int16_t(int16_t(IntMath::Add(Runtime.At(Counters, 43), 1))));
					const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 43);
					const GameValue MenuTextEntry =
						Runtime.At(Runtime.Field(Self, FieldId::SessionResourcesMenuText), 2);
					const GameValue MapObjects7 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

					if (Counter >=
						Runtime.Length(Runtime.At(MenuTextEntry,
							Runtime.At(Runtime.At(MapObjects7,
										   Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0)),
								2))))
					{
						if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) == 31)
						{
							Runtime.SetField(Self, FieldId::ProgressDataItemEnabled, 1);
							Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
							Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
							const GameValue MapObjects2 = Runtime.Field(Self, FieldId::GameSessionMapObjects);
							GameSessionLogic::SetObjectAction(Runtime,
								Self,
								Runtime.At(
									MapObjects2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 48)),
								2,
								1);
						}
						else
						{
							if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) != 24 &&
								Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) != 27 &&
								Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) != 28)
							{
								if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) == 29)
								{
									Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
									Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 43, int16_t(0));
									Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(0));
									GameSessionLogic::ResetMenus(Runtime, Self);
									GameSessionLogic::ConfigureStageMarker(Runtime, Self);
									GameSessionLogic::StopMusic(Runtime, Self);
									GameSessionLogic::ResetMenus(Runtime, Self);
									GameSessionLogic::ConfigureStageMarker(Runtime, Self);
									GameCanvasLogic::LayoutMenuText(
										Runtime, Runtime.Field(Self, FieldId::GameSessionCanvas));
									Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 32, int16_t(1));
									Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 1);
									DrawingContextLogic::PushState(
										Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 4);
									DrawingContextLogic::PushByteState(
										Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 28);
								}
								else
								{
									if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) == 39)
									{
										Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
										DrawingContextLogic::PushState(
											Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
										DrawingContextLogic::PushByteState(
											Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
										Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
										Runtime.SetAt(
											Runtime.Field(Self, FieldId::SessionTablesCounters), 43, int16_t(0));
										Runtime.SetAt(
											Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(0));
										DrawingContextLogic::PushByteState(Runtime,
											Runtime.Field(
												Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), 0),
												FieldId::BattleActorReactionValues),
											6);
									}
									else
									{
										if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) ==
											156)
										{
											Runtime.SetAt(
												Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
											Runtime.SetAt(
												Runtime.Field(Self, FieldId::SessionTablesCounters), 43, int16_t(0));
											Runtime.SetAt(
												Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(0));
											Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
											DrawingContextLogic::PushState(
												Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
											DrawingContextLogic::PushByteState(
												Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
											GameSessionLogic::SetStageCounters(Runtime, Self, 1, 220, 0, 1, 1);
										}
										else
										{
											if (Runtime.At(
													Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) == 157)
											{
												Runtime.SetAt(
													Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
												Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters),
													43,
													int16_t(0));
												Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters),
													44,
													int16_t(0));
												Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
												DrawingContextLogic::PushState(
													Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
												DrawingContextLogic::PushByteState(
													Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
												Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters),
													97,
													int16_t(1));
											}
											else
											{
												if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues),
														0) == 158)
												{
													Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters),
														47,
														int16_t(0));
													Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters),
														44,
														int16_t(0));
													Runtime.SetAt(
														Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
													GameSessionLogic::OpenStageMenu(Runtime, Self);
												}
												else
												{
													Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
													DrawingContextLogic::PushState(
														Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
													DrawingContextLogic::PushByteState(
														Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
													Runtime.SetAt(
														Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
													Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters),
														43,
														int16_t(0));
													Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters),
														44,
														int16_t(0));
												}
											}
										}
									}
								}
							}
							else
							{
								if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 16) == 0)
								{
									Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 16, 1);
								}

								Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 43, int16_t(0));
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(0));
								GameSessionLogic::OpenMenuPage(Runtime, Self);
							}
						}
					}
					else
					{
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 47, int16_t(0));
						GameSessionLogic::ConfigureStageMarker(Runtime, Self);
						const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
						const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
						GameSessionLogic::ConfigureStageObject(Runtime,
							Self,
							InventoryObject,
							9,
							9,
							Counter2,
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
							1,
							27,
							1,
							1,
							-1,
							2,
							1);
					}

					break;
				}
				case 8:
				{
					const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
					Runtime.SetAt(Counters, 43, int16_t(int16_t(IntMath::Add(Runtime.At(Counters, 43), 1))));
					const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 43);
					const GameValue MenuTextEntry =
						Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionResourcesMenuText), 0), 0);
					const GameValue MapObjects7 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

					if (Counter >=
						Runtime.Length(Runtime.At(MenuTextEntry,
							Runtime.At(Runtime.At(MapObjects7,
										   Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0)),
								2))))
					{
						if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) >= 1 &&
							Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) <= 11)
						{
							GameSessionLogic::TriggerEvent(Runtime,
								Self,
								IntMath::Add(
									Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0), 11));
						}

						if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) == 161)
						{
							GameSessionLogic::GrantBonus(Runtime, Self, 1);
						}

						Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 43, int16_t(0));
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(0));
						Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
						DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
						DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
					}

					break;
				}
				case 15:
				{
					const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
					Runtime.SetAt(Counters, 43, int16_t(int16_t(IntMath::Add(Runtime.At(Counters, 43), 1))));
					const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 43);
					const GameValue MenuTextEntry =
						Runtime.At(Runtime.Field(Self, FieldId::SessionResourcesMenuText), 3);
					const GameValue MapObjects7 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

					if (Counter >=
						Runtime.Length(Runtime.At(MenuTextEntry,
							Runtime.At(Runtime.At(MapObjects7,
										   Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0)),
								2))))
					{
						Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 43, int16_t(0));
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(0));
						Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
						DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
						DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
					}
					else
					{
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 47, int16_t(0));
						GameSessionLogic::ConfigureStageMarker(Runtime, Self);
						const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
						const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
						GameSessionLogic::ConfigureStageObject(Runtime,
							Self,
							InventoryObject,
							9,
							9,
							Counter2,
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
							1,
							27,
							1,
							1,
							-1,
							2,
							1);
					}

					break;
				}
				case 16:
				{
					if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) == 167)
					{
						Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 43, int16_t(0));
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(0));
						Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
						DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
						DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
					}

					break;
				}
				default:
				{
					break;
				}
			}
		}
	}

	if (GameSessionLogic::IsHeld(Runtime, Self, -6) != 1 && GameSessionLogic::IsHeld(Runtime, Self, -5) != 1 &&
		GameSessionLogic::IsHeld(Runtime, Self, 53) != 1)
	{
		if (GameSessionLogic::IsHeld(Runtime, Self, -7) != 1)
		{
			return;
		}

		GameSessionLogic::SetKeyState(Runtime, Self, -7, 0);
		const GameValue MapObjects6 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

		if (Runtime.At(Runtime.At(MapObjects6, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0)),
				1) != 9)
		{
			return;
		}

		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(0));
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 47, int16_t(0));
		Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
		Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
		DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
		DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
		return;
	}

	const GameValue MapObjects4 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

	if (Runtime.At(
			Runtime.At(MapObjects4, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0)), 1) == 9)
	{
		GameSessionLogic::SetKeyState(Runtime, Self, -6, 0);
		GameSessionLogic::SetKeyState(Runtime, Self, -5, 0);
		GameSessionLogic::SetKeyState(Runtime, Self, 53, 0);
	}

	const GameValue MapObjects5 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

	switch (int(
		Runtime.At(Runtime.At(MapObjects5, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0)), 1)))
	{
		case 9:
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) != 128 &&
				Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) != 129 &&
				Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) != 160)
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) < 116)
				{
					return;
				}

				if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) > 125)
				{
					return;
				}

				GameSessionLogic::EquipItem(
					Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 12));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(0));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 47, int16_t(0));
				Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
				Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
				DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
				DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
				return;
			}

			if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataStageSelection), 0) == 2 &&
				Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 26) == 0)
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 26, 1);
				Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 47, int16_t(0));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(0));
				Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
				DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
				DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
				GameSessionLogic::SetStageCounters(Runtime, Self, 1, 100, 0, 3, 1);
				return;
			}

			if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataStageSelection), 0) != 6 &&
				Runtime.At(Runtime.Field(Self, FieldId::ProgressDataStageSelection), 0) != 14 &&
				Runtime.At(Runtime.Field(Self, FieldId::ProgressDataStageSelection), 0) != 19)
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 47, int16_t(0));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(0));
				Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
				GameSessionLogic::OpenStageMenu(Runtime, Self);
				return;
			}

			const GameValue HeroEntry =
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet), 0);

			if (HeroEntry <
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet), 1))
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 47, int16_t(0));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(0));
				GameSessionLogic::TriggerEvent(Runtime, Self, 161);
				return;
			}

			const GameValue Wallet =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet);
			const GameValue WalletEntry = Runtime.At(Wallet, 0);
			Runtime.SetAt(Wallet,
				0,
				IntMath::Subtract(WalletEntry,
					Runtime.At(
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet), 1)));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 47, int16_t(0));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(0));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 51, int16_t(3750));
			Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
			GameSessionLogic::OpenStageMenu(Runtime, Self);
			return;
		}
		default:
		{
			return;
		}
	}
}

void GameSessionLogic::NavigateMenu(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::GameSessionKeyTicks) == 0)
	{
		GameValue NavigateMenuSelection = 0;
		GameValue Index = 0;
		GameValue NavigateMenuSelection2 = 0;
		GameValue NavigateMenuSelection3 = -1;
		GameValue NavigateMenuSelection4 = 0;

		switch (int(Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0)))
		{
			case 1:
			{
				if (Runtime.Field(Self, FieldId::GameSessionDialogState) == 0 &&
					Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 73) == 1)
				{
					if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 34) > 0)
					{
						NavigateMenuSelection2 = Runtime.Field(Self, FieldId::SessionTablesMainChoices);
					}
					else
					{
						NavigateMenuSelection2 = Runtime.Field(Self, FieldId::SessionTablesMenuChoices);
					}

					NavigateMenuSelection3 = 3;
				}

				break;
			}
			case 2:
			{
				NavigateMenuSelection = Runtime.Field(Self, FieldId::SessionTablesPauseChoices);
				NavigateMenuSelection3 = 0;
				break;
			}
			case 11:
			{
				const GameValue MenuPages = Runtime.Field(Self, FieldId::SessionTablesMenuPages);

				switch (int(Runtime.At(MenuPages, Runtime.Field(Self, FieldId::GameSessionActivePage))))
				{
					case 21:
					{
						Index = Runtime.Field(Self, FieldId::SessionTablesMenuPages);
						NavigateMenuSelection3 = 1;
						break;
					}
					case 22:
					{
						const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

						if (Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage)) == 0)
						{
							NavigateMenuSelection = Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder);
							Index = Runtime.Field(Self, FieldId::SessionTablesMenuPages);
							NavigateMenuSelection3 = 2;
							NavigateMenuSelection4 = 1;
						}

						break;
					}
					case 23:
					{
						const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

						if (Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage)) == 0)
						{
							NavigateMenuSelection = Runtime.Field(Self, FieldId::SessionTablesItemOrder);
							Index = Runtime.Field(Self, FieldId::SessionTablesMenuPages);
							NavigateMenuSelection3 = 2;
							NavigateMenuSelection4 = 3;
						}

						break;
					}
					case 24:
					{
						NavigateMenuSelection = Runtime.Field(Self, FieldId::SessionTablesMenuLayout);
						Index = Runtime.Field(Self, FieldId::SessionTablesMenuPages);
						NavigateMenuSelection3 = 2;
						NavigateMenuSelection4 = 3;
						break;
					}
					case 25:
					{
						NavigateMenuSelection = Runtime.Field(Self, FieldId::SessionTablesMenuSpacing);
						Index = Runtime.Field(Self, FieldId::SessionTablesMenuPages);
						NavigateMenuSelection3 = 2;
						NavigateMenuSelection4 = 3;
						break;
					}
					default:
					{
						break;
					}
				}

				break;
			}
			case 12:
			{
				const GameValue InventoryChoices = Runtime.Field(Self, FieldId::SessionTablesInventoryChoices);

				switch (int(Runtime.At(InventoryChoices, Runtime.Field(Self, FieldId::GameSessionActivePage))))
				{
					case 27:
					{
						const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

						if (Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage)) == 0 &&
							Runtime.Field(Self, FieldId::GameSessionDialogState) == 0)
						{
							NavigateMenuSelection = Runtime.Field(Self, FieldId::SessionTablesStatChanges);
							Index = Runtime.Field(Self, FieldId::SessionTablesInventoryChoices);
							NavigateMenuSelection3 = 2;
							NavigateMenuSelection4 = 3;
						}

						break;
					}
					case 28:
					{
						const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

						if (Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage)) == 0 &&
							Runtime.Field(Self, FieldId::GameSessionDialogState) == 0)
						{
							NavigateMenuSelection = Runtime.Field(Self, FieldId::SessionTablesEquipmentMenuOrder);
							Index = Runtime.Field(Self, FieldId::SessionTablesInventoryChoices);
							NavigateMenuSelection3 = 2;
							NavigateMenuSelection4 = 3;
						}

						break;
					}
					default:
					{
						break;
					}
				}

				break;
			}
			case 14:
			{
				break;
			}
			default:
			{
				break;
			}
			case 28:
			{
				const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

				if (Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage)) == 0 &&
					Runtime.Field(Self, FieldId::GameSessionDialogState) == 0)
				{
					NavigateMenuSelection = Runtime.Field(Self, FieldId::SessionTablesMenuOrder);
					NavigateMenuSelection3 = 0;
					NavigateMenuSelection4 = 3;
				}

				const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

				if (Runtime.At(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage)) == 1)
				{
					NavigateMenuSelection = Runtime.Field(Self, FieldId::SessionTablesMenuLayout);
					NavigateMenuSelection3 = 0;
					NavigateMenuSelection4 = 3;
				}

				break;
			}
			case 32:
			{
				const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

				if (Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage)) == 0)
				{
					NavigateMenuSelection = Runtime.Field(Self, FieldId::SessionTablesCollectionChoices);
					NavigateMenuSelection3 = 0;
				}

				break;
			}
		}

		if ((NavigateMenuSelection3 == 0 || NavigateMenuSelection3 == 2) && Runtime.Length(NavigateMenuSelection) > 0 &&
			(NavigateMenuSelection != 0))
		{
			if (GameSessionLogic::IsHeld(Runtime, Self, -1) == 1 || GameSessionLogic::IsHeld(Runtime, Self, 50) == 1)
			{
				const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
				const GameValue MenuSelection =
					Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
				const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

				if (Runtime.At(Runtime.At(MenuSelection,
								   Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage))),
						0) > 0)
				{
					const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue MenuSelection2 =
						Runtime.At(MenuSelections2, Runtime.Field(Self, FieldId::GameSessionActivePage));
					const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					const GameValue MenuSelectionEntry = Runtime.At(
						MenuSelection2, Runtime.At(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage)));
					Runtime.SetAt(
						MenuSelectionEntry, 0, int8_t(int8_t(IntMath::Subtract(Runtime.At(MenuSelectionEntry, 0), 1))));
					const GameValue MenuSelections3 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue MenuSelection3 =
						Runtime.At(MenuSelections3, Runtime.Field(Self, FieldId::GameSessionActivePage));
					const GameValue MenuLayers3 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

					if (Runtime.At(Runtime.At(MenuSelection3,
									   Runtime.At(MenuLayers3, Runtime.Field(Self, FieldId::GameSessionActivePage))),
							1) > 0)
					{
						const GameValue MenuSelections4 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
						const GameValue MenuSelection4 =
							Runtime.At(MenuSelections4, Runtime.Field(Self, FieldId::GameSessionActivePage));
						const GameValue MenuLayers4 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
						const GameValue MenuSelectionEntry2 = Runtime.At(MenuSelection4,
							Runtime.At(MenuLayers4, Runtime.Field(Self, FieldId::GameSessionActivePage)));
						Runtime.SetAt(MenuSelectionEntry2,
							1,
							int8_t(int8_t(IntMath::Subtract(Runtime.At(MenuSelectionEntry2, 1), 1))));
					}
					else
					{
						const GameValue MenuSelections4 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
						const GameValue MenuSelection4 =
							Runtime.At(MenuSelections4, Runtime.Field(Self, FieldId::GameSessionActivePage));
						const GameValue MenuLayers4 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
						const GameValue MenuSelectionEntry2 = Runtime.At(MenuSelection4,
							Runtime.At(MenuLayers4, Runtime.Field(Self, FieldId::GameSessionActivePage)));
						Runtime.SetAt(MenuSelectionEntry2,
							2,
							int8_t(int8_t(IntMath::Subtract(Runtime.At(MenuSelectionEntry2, 2), 1))));
					}
				}
				else
				{
					const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue MenuSelection2 =
						Runtime.At(MenuSelections2, Runtime.Field(Self, FieldId::GameSessionActivePage));
					const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					const GameValue MenuSelectionEntry = Runtime.At(
						MenuSelection2, Runtime.At(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage)));
					Runtime.SetAt(MenuSelectionEntry,
						0,
						int8_t(int8_t(IntMath::Subtract(Runtime.Length(NavigateMenuSelection), 1))));
					const GameValue MenuSelections3 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue MenuSelection3 =
						Runtime.At(MenuSelections3, Runtime.Field(Self, FieldId::GameSessionActivePage));
					const GameValue MenuLayers3 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					const GameValue MenuSelectionEntry2 = Runtime.At(
						MenuSelection3, Runtime.At(MenuLayers3, Runtime.Field(Self, FieldId::GameSessionActivePage)));
					const GameValue Matches = Runtime.Length(NavigateMenuSelection) >= NavigateMenuSelection4;
					const GameValue Index2 = 2;
					const GameValue NavigateMenuStep = Matches == 0
						? 0
						: IntMath::Subtract(Runtime.Length(NavigateMenuSelection), NavigateMenuSelection4);
					Runtime.SetAt(MenuSelectionEntry2, Index2, int8_t(NavigateMenuStep));
					const GameValue MenuSelections4 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue MenuSelection4 =
						Runtime.At(MenuSelections4, Runtime.Field(Self, FieldId::GameSessionActivePage));
					const GameValue MenuLayers4 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					const GameValue MenuSelectionEntry3 = Runtime.At(
						MenuSelection4, Runtime.At(MenuLayers4, Runtime.Field(Self, FieldId::GameSessionActivePage)));
					const GameValue MenuSelections5 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue MenuSelection5 =
						Runtime.At(MenuSelections5, Runtime.Field(Self, FieldId::GameSessionActivePage));
					const GameValue MenuLayers5 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					const GameValue ActivePageEntry =
						Runtime.At(Runtime.At(MenuSelection5,
									   Runtime.At(MenuLayers5, Runtime.Field(Self, FieldId::GameSessionActivePage))),
							0);
					const GameValue MenuSelections6 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue MenuSelection6 =
						Runtime.At(MenuSelections6, Runtime.Field(Self, FieldId::GameSessionActivePage));
					const GameValue MenuLayers6 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					Runtime.SetAt(MenuSelectionEntry3,
						1,
						int8_t(int8_t(IntMath::Subtract(ActivePageEntry,
							Runtime.At(
								Runtime.At(MenuSelection6,
									Runtime.At(MenuLayers6, Runtime.Field(Self, FieldId::GameSessionActivePage))),
								2)))));
				}

				GameCanvasLogic::LayoutMenuText(Runtime, Runtime.Field(Self, FieldId::GameSessionCanvas));
			}

			if (GameSessionLogic::IsHeld(Runtime, Self, -2) == 1 || GameSessionLogic::IsHeld(Runtime, Self, 56) == 1)
			{
				const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
				const GameValue MenuSelection =
					Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
				const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
				const GameValue ActivePageEntry =
					Runtime.At(Runtime.At(MenuSelection,
								   Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage))),
						0);

				if (ActivePageEntry < IntMath::Subtract(Runtime.Length(NavigateMenuSelection), 1))
				{
					const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue MenuSelection2 =
						Runtime.At(MenuSelections2, Runtime.Field(Self, FieldId::GameSessionActivePage));
					const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					const GameValue MenuSelectionEntry = Runtime.At(
						MenuSelection2, Runtime.At(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage)));
					Runtime.SetAt(
						MenuSelectionEntry, 0, int8_t(int8_t(IntMath::Add(Runtime.At(MenuSelectionEntry, 0), 1))));
					const GameValue MenuSelections3 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue MenuSelection3 =
						Runtime.At(MenuSelections3, Runtime.Field(Self, FieldId::GameSessionActivePage));
					const GameValue MenuLayers3 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					const GameValue ActivePageEntry2 =
						Runtime.At(Runtime.At(MenuSelection3,
									   Runtime.At(MenuLayers3, Runtime.Field(Self, FieldId::GameSessionActivePage))),
							1);

					if (ActivePageEntry2 < IntMath::Subtract(NavigateMenuSelection4, 1))
					{
						const GameValue MenuSelections4 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
						const GameValue MenuSelection4 =
							Runtime.At(MenuSelections4, Runtime.Field(Self, FieldId::GameSessionActivePage));
						const GameValue MenuLayers4 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
						const GameValue MenuSelectionEntry2 = Runtime.At(MenuSelection4,
							Runtime.At(MenuLayers4, Runtime.Field(Self, FieldId::GameSessionActivePage)));
						Runtime.SetAt(MenuSelectionEntry2,
							1,
							int8_t(int8_t(IntMath::Add(Runtime.At(MenuSelectionEntry2, 1), 1))));
					}
					else
					{
						const GameValue MenuSelections4 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
						const GameValue MenuSelection4 =
							Runtime.At(MenuSelections4, Runtime.Field(Self, FieldId::GameSessionActivePage));
						const GameValue MenuLayers4 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
						const GameValue MenuSelectionEntry2 = Runtime.At(MenuSelection4,
							Runtime.At(MenuLayers4, Runtime.Field(Self, FieldId::GameSessionActivePage)));
						Runtime.SetAt(MenuSelectionEntry2,
							2,
							int8_t(int8_t(IntMath::Add(Runtime.At(MenuSelectionEntry2, 2), 1))));
					}
				}
				else
				{
					const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue MenuSelection2 =
						Runtime.At(MenuSelections2, Runtime.Field(Self, FieldId::GameSessionActivePage));
					const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					Runtime.SetAt(Runtime.At(MenuSelection2,
									  Runtime.At(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage))),
						0,
						int8_t(0));
					const GameValue MenuSelections3 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue MenuSelection3 =
						Runtime.At(MenuSelections3, Runtime.Field(Self, FieldId::GameSessionActivePage));
					const GameValue MenuLayers3 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					Runtime.SetAt(Runtime.At(MenuSelection3,
									  Runtime.At(MenuLayers3, Runtime.Field(Self, FieldId::GameSessionActivePage))),
						1,
						int8_t(0));
					const GameValue MenuSelections4 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue MenuSelection4 =
						Runtime.At(MenuSelections4, Runtime.Field(Self, FieldId::GameSessionActivePage));
					const GameValue MenuLayers4 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					Runtime.SetAt(Runtime.At(MenuSelection4,
									  Runtime.At(MenuLayers4, Runtime.Field(Self, FieldId::GameSessionActivePage))),
						2,
						int8_t(0));
				}

				GameCanvasLogic::LayoutMenuText(Runtime, Runtime.Field(Self, FieldId::GameSessionCanvas));
			}
		}

		if ((NavigateMenuSelection3 == 1 || NavigateMenuSelection3 == 2) && Runtime.Length(Index) > 0)
		{
			const GameValue Index2 = Index;

			if (Index != 0)
			{
				if (GameSessionLogic::IsHeld(Runtime, Self, -3) == 1 ||
					GameSessionLogic::IsHeld(Runtime, Self, 52) == 1)
				{
					if (Runtime.Field(Self, FieldId::GameSessionActivePage) > 0)
					{
						Runtime.SetField(Self,
							FieldId::GameSessionActivePage,
							int8_t(IntMath::Subtract(Runtime.Field(Self, FieldId::GameSessionActivePage), 1)));
					}
					else
					{
						Runtime.SetField(
							Self, FieldId::GameSessionActivePage, int8_t(IntMath::Subtract(Runtime.Length(Index), 1)));
					}

					if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0) == 11)
					{
						const GameValue MenuPages = Runtime.Field(Self, FieldId::SessionTablesMenuPages);

						if (Runtime.At(MenuPages, Runtime.Field(Self, FieldId::GameSessionActivePage)) == 22)
						{
							const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							const GameValue MenuSelection =
								Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
							const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
							const GameValue MenuSelectionEntry = Runtime.At(MenuSelection,
								Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage)));
							const GameValue Hero = Runtime.Field(
								Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory);
							Runtime.SetAt(MenuSelectionEntry,
								0,
								int8_t(int8_t(DrawingContextLogic::FindByte(
									Runtime, Hero, Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder)))));
							const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							const GameValue MenuSelection2 =
								Runtime.At(MenuSelections2, Runtime.Field(Self, FieldId::GameSessionActivePage));
							const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
							const GameValue MenuSelectionEntry2 = Runtime.At(MenuSelection2,
								Runtime.At(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage)));
							const GameValue Matches =
								Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder)) >=
								NavigateMenuSelection4;
							const GameValue Index3 = 2;

							GameValue NavigateMenuSelection5 = 0;

							if (Matches == 0)
							{
								NavigateMenuSelection5 = 0;
							}
							else
							{
								const GameValue MenuSelections3 =
									Runtime.Field(Self, FieldId::GameSessionMenuSelections);
								const GameValue MenuSelection3 =
									Runtime.At(MenuSelections3, Runtime.Field(Self, FieldId::GameSessionActivePage));
								const GameValue MenuLayers3 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
								const GameValue ActivePageEntry = Runtime.At(
									Runtime.At(MenuSelection3,
										Runtime.At(MenuLayers3, Runtime.Field(Self, FieldId::GameSessionActivePage))),
									0);

								if (ActivePageEntry >= IntMath::Subtract(Runtime.Length(Runtime.Field(Self,
																			 FieldId::SessionTablesEquipmentOrder)),
														   NavigateMenuSelection4))
								{
									NavigateMenuSelection5 = IntMath::Subtract(
										Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder)),
										NavigateMenuSelection4);
								}
								else
								{
									const GameValue MenuSelections4 =
										Runtime.Field(Self, FieldId::GameSessionMenuSelections);
									const GameValue MenuSelection4 = Runtime.At(
										MenuSelections4, Runtime.Field(Self, FieldId::GameSessionActivePage));
									const GameValue MenuLayers4 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
									NavigateMenuSelection5 =
										Runtime.At(Runtime.At(MenuSelection4,
													   Runtime.At(MenuLayers4,
														   Runtime.Field(Self, FieldId::GameSessionActivePage))),
											0);
								}
							}

							Runtime.SetAt(MenuSelectionEntry2, Index3, int8_t(NavigateMenuSelection5));
							const GameValue MenuSelections5 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							const GameValue MenuSelection5 =
								Runtime.At(MenuSelections5, Runtime.Field(Self, FieldId::GameSessionActivePage));
							const GameValue MenuLayers5 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
							const GameValue MenuSelectionEntry3 = Runtime.At(MenuSelection5,
								Runtime.At(MenuLayers5, Runtime.Field(Self, FieldId::GameSessionActivePage)));
							const GameValue MenuSelections6 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							const GameValue MenuSelection6 =
								Runtime.At(MenuSelections6, Runtime.Field(Self, FieldId::GameSessionActivePage));
							const GameValue MenuLayers6 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
							const GameValue ActivePageEntry2 = Runtime.At(
								Runtime.At(MenuSelection6,
									Runtime.At(MenuLayers6, Runtime.Field(Self, FieldId::GameSessionActivePage))),
								0);
							const GameValue MenuSelections7 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							const GameValue MenuSelection7 =
								Runtime.At(MenuSelections7, Runtime.Field(Self, FieldId::GameSessionActivePage));
							const GameValue MenuLayers7 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
							Runtime.SetAt(MenuSelectionEntry3,
								1,
								int8_t(int8_t(IntMath::Subtract(ActivePageEntry2,
									Runtime.At(Runtime.At(MenuSelection7,
												   Runtime.At(MenuLayers7,
													   Runtime.Field(Self, FieldId::GameSessionActivePage))),
										2)))));
							const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
							const GameValue MenuSelections8 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							Runtime.SetAt(Counters,
								46,
								int16_t(int16_t(
									Runtime.At(Runtime.At(Runtime.At(MenuSelections8,
															  Runtime.Field(Self, FieldId::GameSessionActivePage)),
												   0),
										0))));
							GameValue Index4 = 0;

							while (Index4 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataEquipmentImages)))
							{
								const GameValue EquipmentImageEntry =
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), 24);
								const GameValue EquipmentImageEntry2 =
									Runtime.At(Runtime.Field(Self, FieldId::ProgressDataEquipmentImages), Index4);
								const GameValue EquipmentImageEntry3 =
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), 24);
								const GameValue EquipmentRows = Runtime.Field(Self, FieldId::ProgressDataEquipmentRows);
								const GameValue UpgradeRows = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
								const GameValue EquipmentOrder =
									Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder);
								Runtime.SetAt(EquipmentImageEntry,
									EquipmentImageEntry2,
									Runtime.At(EquipmentImageEntry3,
										Runtime.At(
											Runtime.At(EquipmentRows,
												Runtime.At(Runtime.At(UpgradeRows,
															   Runtime.At(EquipmentOrder,
																   Runtime.At(Runtime.Field(
																				  Self, FieldId::SessionTablesCounters),
																	   46))),
													1)),
											Index4)));
								Index4 = IntMath::Add(Index4, 1);
							}

							const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
							const GameValue Counter =
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
							GameSessionLogic::ConfigureStageObject(Runtime,
								Self,
								InventoryObject,
								11,
								52,
								Counter,
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
								1,
								24,
								1,
								1,
								-1,
								2,
								0);
						}
					}

					GameCanvasLogic::LayoutMenuText(Runtime, Runtime.Field(Self, FieldId::GameSessionCanvas));
				}

				if (GameSessionLogic::IsHeld(Runtime, Self, -4) == 1 ||
					GameSessionLogic::IsHeld(Runtime, Self, 54) == 1)
				{
					const GameValue ActivePage = Runtime.Field(Self, FieldId::GameSessionActivePage);

					if (ActivePage < IntMath::Subtract(Runtime.Length(Index2), 1))
					{
						Runtime.SetField(Self,
							FieldId::GameSessionActivePage,
							int8_t(IntMath::Add(Runtime.Field(Self, FieldId::GameSessionActivePage), 1)));
					}
					else
					{
						Runtime.SetField(Self, FieldId::GameSessionActivePage, 0);
					}

					if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0) == 11)
					{
						const GameValue MenuPages = Runtime.Field(Self, FieldId::SessionTablesMenuPages);

						if (Runtime.At(MenuPages, Runtime.Field(Self, FieldId::GameSessionActivePage)) == 22)
						{
							const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							const GameValue MenuSelection =
								Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
							const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
							const GameValue MenuSelectionEntry = Runtime.At(MenuSelection,
								Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage)));
							const GameValue Hero = Runtime.Field(
								Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory);
							Runtime.SetAt(MenuSelectionEntry,
								0,
								int8_t(int8_t(DrawingContextLogic::FindByte(
									Runtime, Hero, Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder)))));
							const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							const GameValue MenuSelection2 =
								Runtime.At(MenuSelections2, Runtime.Field(Self, FieldId::GameSessionActivePage));
							const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
							const GameValue MenuSelectionEntry2 = Runtime.At(MenuSelection2,
								Runtime.At(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage)));
							const GameValue Matches =
								Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder)) >=
								NavigateMenuSelection4;
							const GameValue Index3 = 2;

							GameValue NavigateMenuSelection6 = 0;

							if (Matches == 0)
							{
								NavigateMenuSelection6 = 0;
							}
							else
							{
								const GameValue MenuSelections3 =
									Runtime.Field(Self, FieldId::GameSessionMenuSelections);
								const GameValue MenuSelection3 =
									Runtime.At(MenuSelections3, Runtime.Field(Self, FieldId::GameSessionActivePage));
								const GameValue MenuLayers3 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
								const GameValue ActivePageEntry = Runtime.At(
									Runtime.At(MenuSelection3,
										Runtime.At(MenuLayers3, Runtime.Field(Self, FieldId::GameSessionActivePage))),
									0);

								if (ActivePageEntry >= IntMath::Subtract(Runtime.Length(Runtime.Field(Self,
																			 FieldId::SessionTablesEquipmentOrder)),
														   NavigateMenuSelection4))
								{
									NavigateMenuSelection6 = IntMath::Subtract(
										Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder)),
										NavigateMenuSelection4);
								}
								else
								{
									const GameValue MenuSelections4 =
										Runtime.Field(Self, FieldId::GameSessionMenuSelections);
									const GameValue MenuSelection4 = Runtime.At(
										MenuSelections4, Runtime.Field(Self, FieldId::GameSessionActivePage));
									const GameValue MenuLayers4 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
									NavigateMenuSelection6 =
										Runtime.At(Runtime.At(MenuSelection4,
													   Runtime.At(MenuLayers4,
														   Runtime.Field(Self, FieldId::GameSessionActivePage))),
											0);
								}
							}

							Runtime.SetAt(MenuSelectionEntry2, Index3, int8_t(NavigateMenuSelection6));
							const GameValue MenuSelections5 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							const GameValue MenuSelection5 =
								Runtime.At(MenuSelections5, Runtime.Field(Self, FieldId::GameSessionActivePage));
							const GameValue MenuLayers5 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
							const GameValue MenuSelectionEntry3 = Runtime.At(MenuSelection5,
								Runtime.At(MenuLayers5, Runtime.Field(Self, FieldId::GameSessionActivePage)));
							const GameValue MenuSelections6 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							const GameValue MenuSelection6 =
								Runtime.At(MenuSelections6, Runtime.Field(Self, FieldId::GameSessionActivePage));
							const GameValue MenuLayers6 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
							const GameValue ActivePageEntry2 = Runtime.At(
								Runtime.At(MenuSelection6,
									Runtime.At(MenuLayers6, Runtime.Field(Self, FieldId::GameSessionActivePage))),
								0);
							const GameValue MenuSelections7 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							const GameValue MenuSelection7 =
								Runtime.At(MenuSelections7, Runtime.Field(Self, FieldId::GameSessionActivePage));
							const GameValue MenuLayers7 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
							Runtime.SetAt(MenuSelectionEntry3,
								1,
								int8_t(int8_t(IntMath::Subtract(ActivePageEntry2,
									Runtime.At(Runtime.At(MenuSelection7,
												   Runtime.At(MenuLayers7,
													   Runtime.Field(Self, FieldId::GameSessionActivePage))),
										2)))));
							const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
							const GameValue MenuSelections8 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
							Runtime.SetAt(Counters,
								46,
								int16_t(int16_t(
									Runtime.At(Runtime.At(Runtime.At(MenuSelections8,
															  Runtime.Field(Self, FieldId::GameSessionActivePage)),
												   0),
										0))));

							for (GameValue Index4 = 0;
								Index4 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataEquipmentImages));
								Index4 = IntMath::Add(Index4, 1))
							{
								const GameValue EquipmentImageEntry =
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), 24);
								const GameValue EquipmentImageEntry2 =
									Runtime.At(Runtime.Field(Self, FieldId::ProgressDataEquipmentImages), Index4);
								const GameValue EquipmentImageEntry3 =
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), 24);
								const GameValue EquipmentRows = Runtime.Field(Self, FieldId::ProgressDataEquipmentRows);
								const GameValue UpgradeRows = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
								const GameValue EquipmentOrder =
									Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder);
								Runtime.SetAt(EquipmentImageEntry,
									EquipmentImageEntry2,
									Runtime.At(EquipmentImageEntry3,
										Runtime.At(
											Runtime.At(EquipmentRows,
												Runtime.At(Runtime.At(UpgradeRows,
															   Runtime.At(EquipmentOrder,
																   Runtime.At(Runtime.Field(
																				  Self, FieldId::SessionTablesCounters),
																	   46))),
													1)),
											Index4)));
							}

							const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
							const GameValue Counter =
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
							GameSessionLogic::ConfigureStageObject(Runtime,
								Self,
								InventoryObject,
								11,
								52,
								Counter,
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
								1,
								24,
								1,
								1,
								-1,
								2,
								0);
						}
					}

					GameCanvasLogic::LayoutMenuText(Runtime, Runtime.Field(Self, FieldId::GameSessionCanvas));
				}
			}
		}

		if (NavigateMenuSelection3 == 3 && Runtime.Length(NavigateMenuSelection2) > 0 && (NavigateMenuSelection2 != 0))
		{
			if (GameSessionLogic::IsHeld(Runtime, Self, -1) == 1 || GameSessionLogic::IsHeld(Runtime, Self, 50) == 1 ||
				GameSessionLogic::IsHeld(Runtime, Self, -3) == 1 || GameSessionLogic::IsHeld(Runtime, Self, 52) == 1)
			{
				const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
				const GameValue MenuSelection =
					Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
				const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

				if (Runtime.At(Runtime.At(MenuSelection,
								   Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage))),
						0) > 0)
				{
					const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue MenuSelection2 =
						Runtime.At(MenuSelections2, Runtime.Field(Self, FieldId::GameSessionActivePage));
					const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					const GameValue MenuSelectionEntry = Runtime.At(
						MenuSelection2, Runtime.At(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage)));
					Runtime.SetAt(
						MenuSelectionEntry, 0, int8_t(int8_t(IntMath::Subtract(Runtime.At(MenuSelectionEntry, 0), 1))));
				}
				else
				{
					const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue MenuSelection2 =
						Runtime.At(MenuSelections2, Runtime.Field(Self, FieldId::GameSessionActivePage));
					const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					const GameValue MenuSelectionEntry = Runtime.At(
						MenuSelection2, Runtime.At(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage)));
					Runtime.SetAt(MenuSelectionEntry,
						0,
						int8_t(int8_t(IntMath::Subtract(Runtime.Length(NavigateMenuSelection2), 1))));
				}
			}

			if (GameSessionLogic::IsHeld(Runtime, Self, -2) == 1 || GameSessionLogic::IsHeld(Runtime, Self, 56) == 1 ||
				GameSessionLogic::IsHeld(Runtime, Self, -4) == 1 || GameSessionLogic::IsHeld(Runtime, Self, 54) == 1)
			{
				const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
				const GameValue MenuSelection =
					Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
				const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
				const GameValue ActivePageEntry =
					Runtime.At(Runtime.At(MenuSelection,
								   Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage))),
						0);

				if (ActivePageEntry < IntMath::Subtract(Runtime.Length(NavigateMenuSelection2), 1))
				{
					const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue MenuSelection2 =
						Runtime.At(MenuSelections2, Runtime.Field(Self, FieldId::GameSessionActivePage));
					const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					const GameValue MenuSelectionEntry = Runtime.At(
						MenuSelection2, Runtime.At(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage)));
					Runtime.SetAt(
						MenuSelectionEntry, 0, int8_t(int8_t(IntMath::Add(Runtime.At(MenuSelectionEntry, 0), 1))));
				}
				else
				{
					const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
					const GameValue MenuSelection2 =
						Runtime.At(MenuSelections2, Runtime.Field(Self, FieldId::GameSessionActivePage));
					const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					Runtime.SetAt(Runtime.At(MenuSelection2,
									  Runtime.At(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage))),
						0,
						int8_t(0));
				}
			}

			const GameValue MenuSelections3 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
			const GameValue MenuSelection3 =
				Runtime.At(MenuSelections3, Runtime.Field(Self, FieldId::GameSessionActivePage));
			const GameValue MenuLayers3 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
			const GameValue MenuSelectionEntry2 = Runtime.At(
				MenuSelection3, Runtime.At(MenuLayers3, Runtime.Field(Self, FieldId::GameSessionActivePage)));
			const GameValue MenuSelections4 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
			const GameValue MenuSelection4 =
				Runtime.At(MenuSelections4, Runtime.Field(Self, FieldId::GameSessionActivePage));
			const GameValue MenuLayers4 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
			Runtime.SetAt(MenuSelectionEntry2,
				2,
				int8_t(Runtime.At(Runtime.At(MenuSelection4,
									  Runtime.At(MenuLayers4, Runtime.Field(Self, FieldId::GameSessionActivePage))),
					1)));
			const GameValue MenuSelections5 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
			const GameValue MenuSelection5 =
				Runtime.At(MenuSelections5, Runtime.Field(Self, FieldId::GameSessionActivePage));
			const GameValue MenuLayers5 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
			const GameValue MenuSelectionEntry3 = Runtime.At(
				MenuSelection5, Runtime.At(MenuLayers5, Runtime.Field(Self, FieldId::GameSessionActivePage)));
			const GameValue MenuSelections6 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
			const GameValue MenuSelection6 =
				Runtime.At(MenuSelections6, Runtime.Field(Self, FieldId::GameSessionActivePage));
			const GameValue MenuLayers6 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
			Runtime.SetAt(MenuSelectionEntry3,
				1,
				int8_t(Runtime.At(NavigateMenuSelection2,
					Runtime.At(Runtime.At(MenuSelection6,
								   Runtime.At(MenuLayers6, Runtime.Field(Self, FieldId::GameSessionActivePage))),
						0))));
		}
	}

	const GameValue KeyTicks = IntMath::Add(Runtime.Field(Self, FieldId::GameSessionKeyTicks), 1);
	Runtime.SetField(Self, FieldId::GameSessionKeyTicks, KeyTicks);

	if (KeyTicks < 4)
	{
		return;
	}

	Runtime.SetField(Self, FieldId::GameSessionKeyTicks, 0);
}

void GameSessionLogic::OpenMenuPage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 1);
	DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 4);
	DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 12);
	Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 0, 0);
	GameSessionLogic::BuildEquipmentOrder(Runtime, Self);
	GameSessionLogic::ResetMenus(Runtime, Self);
	GameSessionLogic::ConfigureStageMarker(Runtime, Self);
	GameSessionLogic::StopMusic(Runtime, Self);

	if ((Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 52) == 0) &&
		(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 2) == 0) &&
		(DrawingContextLogic::FindByte(Runtime, 2, Runtime.Field(Self, FieldId::SessionTablesStatChanges)) >= 0))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 52, int16_t(1));
		const GameValue MenuSelection =
			Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMenuSelections), 0), 0);
		Runtime.SetAt(MenuSelection,
			0,
			int8_t(int8_t(
				DrawingContextLogic::FindByte(Runtime, 2, Runtime.Field(Self, FieldId::SessionTablesStatChanges)))));
		Runtime.SetAt(
			Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMenuSelections), 0), 0), 2, int8_t(0));
		const GameValue MenuSelection2 =
			Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMenuSelections), 0), 0);
		const GameValue MenuSelection3 =
			Runtime.At(Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMenuSelections), 0), 0), 0);
		Runtime.SetAt(MenuSelection2,
			1,
			int8_t(int8_t(IntMath::Subtract(MenuSelection3,
				Runtime.At(
					Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMenuSelections), 0), 0), 2)))));
		const GameValue Wallet = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet);
		Runtime.SetAt(Wallet, 1, GameSessionLogic::ItemValue(Runtime, Self, 2, 1));
		const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
		Runtime.SetAt(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(0));
		Runtime.SetField(Self, FieldId::GameSessionDialogState, 1);
	}

	for (GameValue Index = 18; Index <= 27; Index = IntMath::Add(Index, 1))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesInventory), Index, 0);
	}

	for (GameValue EquipmentOrderIndex = 0;
		EquipmentOrderIndex < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder));
		EquipmentOrderIndex = IntMath::Add(EquipmentOrderIndex, 1))
	{
		const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
		const GameValue UpgradeRows = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
		const GameValue EquipmentOrderEntry = IntMath::Add(18,
			Runtime.At(Runtime.At(UpgradeRows,
						   Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder), EquipmentOrderIndex)),
				1));
		Runtime.SetAt(Inventory, EquipmentOrderEntry, IntMath::Add(Runtime.At(Inventory, EquipmentOrderEntry), 1));
	}
}

void GameSessionLogic::ProcessMenuSelection(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (GameSessionLogic::IsHeld(Runtime, Self, 53) != 1 && GameSessionLogic::IsHeld(Runtime, Self, -6) != 1 &&
		GameSessionLogic::IsHeld(Runtime, Self, -5) != 1)
	{
		if (GameSessionLogic::IsHeld(Runtime, Self, -7) != 1 && GameSessionLogic::IsHeld(Runtime, Self, -11) != 1)
		{
			if (GameSessionLogic::IsHeld(Runtime, Self, 48) != 1)
			{
				return;
			}

			GameSessionLogic::SetKeyState(Runtime, Self, 48, 0);
			const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

			switch (int(Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage))))
			{
				case 0:
				{
					if (Runtime.Field(Self, FieldId::GameSessionDialogState) != 0)
					{
						return;
					}

					const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(2));
					Runtime.SetField(Self, FieldId::GameSessionDialogState, 1);
					return;
				}
				default:
				{
					return;
				}
			}
		}

		GameSessionLogic::SetKeyState(Runtime, Self, -7, 0);
		GameSessionLogic::SetKeyState(Runtime, Self, -11, 0);
		const GameValue MenuLayers3 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

		switch (int(Runtime.At(MenuLayers3, Runtime.Field(Self, FieldId::GameSessionActivePage))))
		{
			case 0:
			{
				if (Runtime.Field(Self, FieldId::GameSessionDialogState) != 0)
				{
					if (Runtime.Field(Self, FieldId::GameSessionDialogState) != 1)
					{
						return;
					}

					const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					Runtime.SetAt(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(1));
					Runtime.SetField(Self, FieldId::GameSessionDialogState, 1);
					return;
				}

				Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
				DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
				DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
				GameSessionLogic::PlayMusic(Runtime,
					Self,
					Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 0), 0),
					-1);
				Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
				return;
			}
			case 1:
			{
				if (Runtime.Field(Self, FieldId::GameSessionDialogState) != 0)
				{
					return;
				}

				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 32) == 0)
				{
					const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					Runtime.SetAt(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(1));
					Runtime.SetField(Self, FieldId::GameSessionDialogState, 1);
					return;
				}

				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 32) != 1)
				{
					return;
				}

				const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
				Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(0));
				Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
				return;
			}
			case 2:
			{
				if (Runtime.Field(Self, FieldId::GameSessionDialogState) == 0)
				{
					const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					Runtime.SetAt(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(1));
					Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
					return;
				}

				if (Runtime.Field(Self, FieldId::GameSessionDialogState) != 1)
				{
					return;
				}

				const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
				Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(0));
				Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
				return;
			}
			default:
			{
				return;
			}
		}
	}

	GameSessionLogic::SetKeyState(Runtime, Self, 53, 0);
	GameSessionLogic::SetKeyState(Runtime, Self, -6, 0);
	GameSessionLogic::SetKeyState(Runtime, Self, -5, 0);
	const GameValue MenuLayers4 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

	switch (int(Runtime.At(MenuLayers4, Runtime.Field(Self, FieldId::GameSessionActivePage))))
	{
		case 0:
		{
			if (Runtime.Field(Self, FieldId::GameSessionDialogState) != 0)
			{
				return;
			}

			const GameValue UpgradeRows3 = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
			const GameValue HeroEntry2 = Runtime.At(UpgradeRows3,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory));
			const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
			const GameValue MenuSelection =
				Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
			const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

			if (Runtime.At(HeroEntry2,
					IntMath::Add(3,
						IntMath::ShiftLeft(
							Runtime.At(Runtime.At(MenuSelection,
										   Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage))),
								1),
							1))) == 0)
			{
				const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
				Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(1));
				Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
				return;
			}

			const GameValue UpgradeRows4 = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
			const GameValue HeroEntry3 = Runtime.At(UpgradeRows4,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory));
			const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
			const GameValue MenuSelection2 =
				Runtime.At(MenuSelections2, Runtime.Field(Self, FieldId::GameSessionActivePage));
			const GameValue MenuLayers3 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

			if (Runtime.At(HeroEntry3,
					IntMath::Add(3,
						IntMath::ShiftLeft(Runtime.At(Runtime.At(MenuSelection2,
														  Runtime.At(MenuLayers3,
															  Runtime.Field(Self, FieldId::GameSessionActivePage))),
											   1),
							1))) > 0)
			{
				const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
				Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(3));
				Runtime.SetField(Self, FieldId::GameSessionDialogState, 3);
				return;
			}

			const GameValue UpgradeRows5 = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
			const GameValue HeroEntry4 = Runtime.At(UpgradeRows5,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory));
			const GameValue MenuSelections3 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
			const GameValue MenuSelection3 =
				Runtime.At(MenuSelections3, Runtime.Field(Self, FieldId::GameSessionActivePage));
			const GameValue MenuLayers5 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

			if (Runtime.At(HeroEntry4,
					IntMath::Add(3,
						IntMath::ShiftLeft(Runtime.At(Runtime.At(MenuSelection3,
														  Runtime.At(MenuLayers5,
															  Runtime.Field(Self, FieldId::GameSessionActivePage))),
											   1),
							1))) != -1)
			{
				return;
			}

			const GameValue MenuLayers6 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
			Runtime.SetAt(MenuLayers6, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(3));
			Runtime.SetField(Self, FieldId::GameSessionDialogState, 4);
			return;
		}
		case 1:
		{
			if (Runtime.Field(Self, FieldId::GameSessionDialogState) != 0)
			{
				if (Runtime.Field(Self, FieldId::GameSessionDialogState) != 1)
				{
					return;
				}

				GameSessionLogic::PlayMusic(Runtime,
					Self,
					Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 0), 0),
					-1);
				Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
				DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
				DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
				Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
				return;
			}

			const GameValue DialogEvents = Runtime.Field(Self, FieldId::ProgressDataDialogEvents);
			const GameValue MenuLayout2 = Runtime.Field(Self, FieldId::SessionTablesMenuLayout);
			const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
			const GameValue MenuSelection =
				Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
			const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

			if (Runtime.At(
					Runtime.At(DialogEvents,
						Runtime.At(MenuLayout2,
							Runtime.At(Runtime.At(MenuSelection,
										   Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage))),
								0))),
					0) != 1)
			{
				const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
				Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(3));
				Runtime.SetField(Self, FieldId::GameSessionDialogState, 5);
				return;
			}

			const GameValue Wallet =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet);
			const GameValue Hero =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeIndex);
			const GameValue LookupColor = GameCanvasLogic::LookupColor(
				Runtime, Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex));
			const GameValue MenuLayout = Runtime.Field(Self, FieldId::SessionTablesMenuLayout);
			const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
			const GameValue MenuSelection2 =
				Runtime.At(MenuSelections2, Runtime.Field(Self, FieldId::GameSessionActivePage));
			const GameValue MenuLayers3 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
			Runtime.SetAt(Wallet,
				1,
				GameSessionLogic::EnchantmentValue(Runtime,
					Self,
					Hero,
					LookupColor,
					Runtime.At(MenuLayout,
						Runtime.At(Runtime.At(MenuSelection2,
									   Runtime.At(MenuLayers3, Runtime.Field(Self, FieldId::GameSessionActivePage))),
							0))));
			const GameValue HeroEntry =
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet), 0);

			if (HeroEntry >=
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet), 1))
			{
				const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
				Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(2));
				Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
				return;
			}

			const GameValue MenuLayers5 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
			Runtime.SetAt(MenuLayers5, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(3));
			Runtime.SetField(Self, FieldId::GameSessionDialogState, 1);
			return;
		}
		case 2:
		{
			if (Runtime.Field(Self, FieldId::GameSessionDialogState) != 0)
			{
				if (Runtime.Field(Self, FieldId::GameSessionDialogState) != 1)
				{
					return;
				}

				for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
				{
					const GameValue UpgradeRows3 = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
					const GameValue HeroEntry2 = Runtime.At(UpgradeRows3,
						Runtime.Field(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory));

					if (Runtime.At(HeroEntry2, IntMath::Add(3, IntMath::ShiftLeft(Index, 1))) == 1)
					{
						const GameValue UpgradeRows4 = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
						const GameValue HeroEntry3 = Runtime.At(UpgradeRows4,
							Runtime.Field(
								Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory));
						Runtime.SetAt(HeroEntry3, IntMath::Add(3, IntMath::ShiftLeft(Index, 1)), int8_t(0));
						const GameValue UpgradeRows5 = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
						const GameValue HeroEntry4 = Runtime.At(UpgradeRows5,
							Runtime.Field(
								Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory));
						Runtime.SetAt(
							HeroEntry4, IntMath::Add(IntMath::Add(3, IntMath::ShiftLeft(Index, 1)), 1), int8_t(-1));
					}
				}

				const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
				Runtime.SetAt(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(3));
				Runtime.SetField(Self, FieldId::GameSessionDialogState, 2);
				return;
			}

			const GameValue Wallet =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet);
			const GameValue WalletEntry = Runtime.At(Wallet, 0);
			Runtime.SetAt(Wallet,
				0,
				IntMath::Subtract(WalletEntry,
					Runtime.At(
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet), 1)));
			const GameValue UpgradeRows = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
			const GameValue HeroEntry5 = Runtime.At(UpgradeRows,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory));
			const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
			Runtime.SetAt(HeroEntry5,
				IntMath::Add(3,
					IntMath::ShiftLeft(Runtime.At(Runtime.At(Runtime.At(MenuSelections,
																 Runtime.Field(Self, FieldId::GameSessionActivePage)),
													  0),
										   1),
						1)),
				int8_t(1));
			const GameValue UpgradeRows2 = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
			const GameValue HeroEntry6 = Runtime.At(UpgradeRows2,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory));
			const GameValue MenuSelections2 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
			const GameValue AdjustedMenuSelections = IntMath::Add(
				IntMath::Add(3,
					IntMath::ShiftLeft(Runtime.At(Runtime.At(Runtime.At(MenuSelections2,
																 Runtime.Field(Self, FieldId::GameSessionActivePage)),
													  0),
										   1),
						1)),
				1);
			const GameValue MenuLayout2 = Runtime.Field(Self, FieldId::SessionTablesMenuLayout);
			const GameValue MenuSelections3 = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
			Runtime.SetAt(HeroEntry6,
				AdjustedMenuSelections,
				int8_t(Runtime.At(MenuLayout2,
					Runtime.At(
						Runtime.At(Runtime.At(MenuSelections3, Runtime.Field(Self, FieldId::GameSessionActivePage)), 1),
						0))));
			const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
			Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(3));
			Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
			return;
		}
		case 3:
		{
			if (Runtime.Field(Self, FieldId::GameSessionDialogState) != 0)
			{
				if (Runtime.Field(Self, FieldId::GameSessionDialogState) == 1)
				{
					GameSessionLogic::GrantBonus(Runtime, Self, 1);
				}

				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 32) == 0)
				{
					const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
					Runtime.SetAt(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(1));
					Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
					return;
				}

				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 32) != 1)
				{
					return;
				}

				const GameValue MenuLayers2 = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
				Runtime.SetAt(MenuLayers2, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(0));
				Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
				return;
			}

			if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 32) != 0)
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 32) != 1)
				{
					return;
				}

				const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
				Runtime.SetAt(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage), int8_t(0));
				Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
				return;
			}

			Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
			DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
			DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
			GameSessionLogic::PlayMusic(
				Runtime, Self, Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 0), 0), -1);
			Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
			return;
		}
		default:
		{
			return;
		}
	}
}

void GameSessionLogic::UpdateInventoryOrder(
	Engine& Runtime, GameValue Self, GameValue Index, GameValue Index2, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Index >= 0 && Index <= 2)
	{
		Runtime.SetField(Self,
			FieldId::SessionTablesItemOrder,
			GameSessionLogic::InsertByte(
				Runtime, Self, Runtime.Field(Self, FieldId::SessionTablesItemOrder), Index, 1, 0));
		const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
		Runtime.SetAt(Inventory, Index, IntMath::Add(Runtime.At(Inventory, Index), Index2));
	}

	if (Index >= 12 && Index <= 17 || Index == 8)
	{
		Runtime.SetField(Self,
			FieldId::SessionTablesItemOrder,
			GameSessionLogic::InsertByte(
				Runtime, Self, Runtime.Field(Self, FieldId::SessionTablesItemOrder), Index, 1, 0));
		Runtime.SetField(Self,
			FieldId::SessionTablesItemChanges,
			GameSessionLogic::InsertByte(
				Runtime, Self, Runtime.Field(Self, FieldId::SessionTablesItemChanges), Index, 1, 0));
		GameSessionLogic::BuildEquipmentOrder(Runtime, Self);
		const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
		Runtime.SetAt(Inventory, Index, IntMath::Add(Runtime.At(Inventory, Index), Index2));
		const GameValue InventoryEntry = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), Index);
		const GameValue InventoryEntry2 =
			Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 2) == 1 ? 999 : 10;

		if (InventoryEntry > InventoryEntry2)
		{
			const GameValue Inventory2 = Runtime.Field(Self, FieldId::SessionTablesInventory);
			const GameValue InventoryEntry3 =
				Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 2) == 1 ? 999 : 10;
			Runtime.SetAt(Inventory2, Index, InventoryEntry3);
		}
	}

	if (Index >= 18 && Index <= 27)
	{
		const GameValue EquipmentOrder = Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder);
		const GameValue UpgradeRows = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
		Runtime.SetField(Self,
			FieldId::SessionTablesEquipmentOrder,
			GameSessionLogic::ReorderInventory(
				Runtime, Self, EquipmentOrder, UpgradeRows, 1, IntMath::Subtract(Index, 18)));
		GameValue Index3 = 18;

		while (Index3 <= 27)
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesInventory), Index3, 0);
			Index3 = IntMath::Add(Index3, 1);
		}

		for (GameValue EquipmentOrderIndex = 0;
			EquipmentOrderIndex < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder));
			EquipmentOrderIndex = IntMath::Add(EquipmentOrderIndex, 1))
		{
			const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
			const GameValue UpgradeRows3 = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
			const GameValue EquipmentOrderEntry = IntMath::Add(18,
				Runtime.At(
					Runtime.At(UpgradeRows3,
						Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder), EquipmentOrderIndex)),
					1));
			Runtime.SetAt(Inventory, EquipmentOrderEntry, IntMath::Add(Runtime.At(Inventory, EquipmentOrderEntry), 1));
		}

		const GameValue RewardStatus = Runtime.Field(Self, FieldId::ProgressDataRewardStatus);
		const GameValue UpgradeRows2 = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);

		if (Runtime.At(RewardStatus,
				Runtime.At(
					Runtime.At(UpgradeRows2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 12)),
					1)) == 0)
		{
			const GameValue RewardStatus2 = Runtime.Field(Self, FieldId::ProgressDataRewardStatus);
			const GameValue UpgradeRows3 = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
			Runtime.SetAt(RewardStatus2,
				Runtime.At(
					Runtime.At(UpgradeRows3, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 12)), 1),
				int8_t(1));
		}

		if (GameSessionLogic::ProgressScore(Runtime, Self) >= 80)
		{
			GameSessionLogic::TriggerEvent(Runtime, Self, 111);
		}

		GameSessionLogic::BuildEquipmentOrder(Runtime, Self);
	}

	if (Index == 4)
	{
		const GameValue Hero3 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorAttackValues);
		Runtime.SetAt(Hero3, 0, IntMath::Add(Runtime.At(Hero3, 0), 10));
	}
	else
	{
		if (Index == 5)
		{
			const GameValue Hero4 =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHitValues);
			Runtime.SetAt(Hero4, 0, IntMath::Add(Runtime.At(Hero4, 0), 5));
		}
		else
		{
			if (Index == 6)
			{
				const GameValue Health =
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth);
				Runtime.SetAt(Health, 1, IntMath::Add(Runtime.At(Health, 1), 20));
			}
			else
			{
				if (Index == 7)
				{
					const GameValue Energy =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
					Runtime.SetAt(Energy, 1, IntMath::Add(Runtime.At(Energy, 1), 10));
				}
				else
				{
					if (Index != 3)
					{
						if (Index >= 9 && Index <= 11)
						{
							const GameValue UpdateInventoryOrderRow =
								Runtime.LoadTable(GameTables::GameSessionUpdateInventoryOrderRow);

							const GameValue Wallet =
								Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet);
							Runtime.SetAt(Wallet, 1, Runtime.At(UpdateInventoryOrderRow, IntMath::Subtract(Index, 9)));

							if (Runtime.At(Runtime.Field(
											   Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet),
									1) > 9999)
							{
								Runtime.SetAt(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												  FieldId::HeroStatsWallet),
									1,
									9999);
							}

							const GameValue Wallet2 =
								Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet);
							const GameValue WalletEntry = Runtime.At(Wallet2, 0);
							Runtime.SetAt(Wallet2,
								0,
								IntMath::Add(WalletEntry,
									Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												   FieldId::HeroStatsWallet),
										1)));
							Runtime.SetField(Self,
								FieldId::GameSessionModelPlacement,
								AnimationLibraryLogic::ReadPoseBounds(
									Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero)));
							const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
							const GameValue HeroEntry = Runtime.At(
								Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet),
								1);
							const GameValue ModelPlacementEntry =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
							const GameValue ModelPlacementEntry2 = IntMath::Add(ModelPlacementEntry,
								IntMath::ShiftRight(
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2), 1));
							GameSessionLogic::SpawnActorEffect(Runtime,
								Self,
								Hero,
								0,
								HeroEntry,
								ModelPlacementEntry2,
								IntMath::Add(
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1), 10));
						}
					}
					else
					{
						GameValue Index3 = GameSessionLogic::ExperienceForNextLevel(Runtime,
							Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
										   FieldId::BattleActorProgressValues),
								0));

						while (Index3 > 0)
						{
							if (Index3 <= 9999)
							{
								GameSessionLogic::ApplyHeroStats(
									Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero), Index3);
							}
							else
							{
								GameSessionLogic::ApplyHeroStats(
									Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero), 9999);
							}

							Index3 = IntMath::Add(Index3, -9999);
						}
					}
				}
			}
		}
	}

	if (Index < 4)
	{
		return;
	}

	if (Index > 17)
	{
		return;
	}

	Runtime.SetField(Self,
		FieldId::GameSessionModelPlacement,
		AnimationLibraryLogic::ReadPoseBounds(Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero)));
	const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
	const GameValue ModelPlacementEntry3 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
	const GameValue ModelPlacementEntry4 = IntMath::Add(ModelPlacementEntry3,
		IntMath::ShiftRight(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2), 1));
	GameSessionLogic::SpawnActorTrail(Runtime,
		Self,
		Hero2,
		Index,
		ModelPlacementEntry4,
		IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1), 10));
}
