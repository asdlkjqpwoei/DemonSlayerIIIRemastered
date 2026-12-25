#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

GameValue RecordStorageLogic::AccessRecord(Engine& Runtime,
	GameValue Self,
	GameValue RecordIndex,
	GameValue AccessRecordData,
	GameValue Offset,
	GameValue Length,
	GameValue AccessMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	try
	{
		if (AccessMode == 7 || AccessMode == 6)
		{
			if (Runtime.Field(Self, FieldId::RecordStorageHandle) != 0)
			{
				static_cast<void>(Runtime.Field(Self, FieldId::RecordStorageHandle));
				Runtime.SetField(Self, FieldId::RecordStorageHandle, 0);
			}

			if (AccessMode == 7)
			{
				Runtime.DeleteStore(Runtime.Field(Self, FieldId::RecordStorageName));
			}

			return 0;
		}

		if (Runtime.Field(Self, FieldId::RecordStorageHandle) == 0)
		{
			Runtime.SetField(Self,
				FieldId::RecordStorageHandle,
				Runtime.OpenRecordStore(Runtime.Field(Self, FieldId::RecordStorageName), 1));
		}

		switch (int(AccessMode))
		{
			case 0:
			{
				Runtime.SetField(Self,
					FieldId::RecordStorageCount,
					Runtime.RecordCount(Runtime.Field(Self, FieldId::RecordStorageHandle)));
				break;
			}
			case 1:
			{
				static_cast<void>(Runtime.AppendRecord(
					Runtime.Field(Self, FieldId::RecordStorageHandle), AccessRecordData, Offset, Length));
				break;
			}
			case 2:
			{
				Runtime.DeleteRecord(Runtime.Field(Self, FieldId::RecordStorageHandle), RecordIndex);
				break;
			}
			case 3:
			{
				return Runtime.ReadRecord(Runtime.Field(Self, FieldId::RecordStorageHandle), RecordIndex);
			}
			case 4:
			{
				Runtime.ReplaceRecord(
					Runtime.Field(Self, FieldId::RecordStorageHandle), RecordIndex, AccessRecordData, Offset, Length);
				break;
			}
			default:
			{
				break;
			}
		}

		return 0;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return 0;
	}
}

void RecordStorageLogic::Append(Engine& Runtime, GameValue Self, GameValue AppendData, GameValue, GameValue RecordSize)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(RecordStorageLogic::AccessRecord(Runtime, Self, 0, AppendData, 0, RecordSize, 1));
}

void RecordStorageLogic::Close(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(RecordStorageLogic::AccessRecord(Runtime, Self, 0, 0, 0, 0, 6));
}

GameValue RecordStorageLogic::Count(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(RecordStorageLogic::AccessRecord(Runtime, Self, 0, 0, 0, 0, 0));
	return Runtime.Field(Self, FieldId::RecordStorageCount);
}

void RecordStorageLogic::DeleteStore(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(RecordStorageLogic::AccessRecord(Runtime, Self, 0, 0, 0, 0, 7));
}

void RecordStorageLogic::InitializeRecordStorage(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::RecordStorageName, Text);
	static_cast<void>(RecordStorageLogic::AccessRecord(Runtime, Self, 0, 0, 0, 0, 99));
}

GameValue RecordStorageLogic::Read(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return RecordStorageLogic::AccessRecord(Runtime, Self, 1, 0, 0, 0, 3);
}

void RecordStorageLogic::Write(
	Engine& Runtime, GameValue Self, GameValue, GameValue WriteData, GameValue, GameValue RecordSize)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(RecordStorageLogic::AccessRecord(Runtime, Self, 1, WriteData, 0, RecordSize, 4));
}
